#include "hierarchy_builder.hpp"
#include "../util/guards.hpp"
#include "slang/ast/EvalContext.h"
#include "slang/ast/Expression.h"
#include "slang/ast/SemanticFacts.h"
#include "slang/ast/Symbol.h"
#include "slang/ast/symbols/InstanceSymbols.h"
#include "slang/ast/symbols/VariableSymbols.h"
#include "slang/diagnostics/Diagnostics.h"
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <ostream>
#include <print>
#include <slang/syntax/AllSyntax.h>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>


bool xviv::visitor::HierarchyBuilder::isTop() {
	return (m_type_hierarchy_array.size() == 1) ? (m_type_hierarchy_array.back() == m_top_module): false;
}

bool xviv::visitor::HierarchyBuilder::isTopLevel() {
	return m_type_hierarchy_array.size() ? ((m_type_hierarchy_array.size() <= 2) ? (m_type_hierarchy_array.front() == m_top_module): false): false;
}

bool xviv::visitor::HierarchyBuilder::isInsideTop() {
	return (m_type_hierarchy_array.size() > 0) ? (m_type_hierarchy_array.front() == m_top_module): false;
}

xviv::core::SymbolContainer& xviv::visitor::HierarchyBuilder::get_container(std::string_view type, bool is_default_interface) {
	if (is_default_interface) {
		if (!m_default_interface_map.contains(type)) {
			m_default_interface_map[type] = std::make_unique<core::SymbolContainer>(type);
			m_default_interface_map[type]->mark_default_interface();
		}

		return *m_default_interface_map[type].get();
	} else {
		if (!m_module_map.contains(type)) {
			m_module_map[type] = std::make_unique<core::SymbolContainer>(type);
		}

		return *m_module_map[type].get();
	}
}

const xviv::core::ModuleMap& xviv::visitor::HierarchyBuilder::get_module_map() const {
	return m_module_map;
}

const xviv::core::DefaultInterfaceMap& xviv::visitor::HierarchyBuilder::get_default_interface_map() const {
	return m_default_interface_map;
}

const xviv::core::InternalSignalInfoArray& xviv::visitor::HierarchyBuilder::get_internal_signal_info() const {
	return m_internal_signal_array;
}

const xviv::core::TopPortSignalInfoArray& xviv::visitor::HierarchyBuilder::get_top_port_info() const {
	return m_top_port_array;
}

const xviv::core::GenblkArrayMap& xviv::visitor::HierarchyBuilder::get_genblk_array_map() const {
	return m_genblk_array_map;
}


void xviv::visitor::HierarchyBuilder::handle(const slang::ast::ModportPortSymbol& modport_port_symbol) {
	if (m_current_container == nullptr) {
		visitDefault(modport_port_symbol);
		return;
	}

	m_current_container->add_signal(*(const slang::ast::Symbol*)&modport_port_symbol);
}


void xviv::visitor::HierarchyBuilder::handle(const slang::ast::InterfacePortSymbol& interface_port) {
	if (m_current_container == nullptr) {
		visitDefault(interface_port);
		return;
	}
	
	if (const auto* inst_ptr = interface_port.getConnection().first) {
		const auto& inst = inst_ptr->as<slang::ast::InstanceSymbol>();
		
		visit(inst);
    }

	m_current_container->add_interface_port(interface_port.name, interface_port.interfaceDef->name, interface_port.modport);
}

template <typename T>
static void EvalTypes(const T& symbol) {
	if (!symbol.getType().isError()) return;

	const auto* type_syntax = symbol.getDeclaredType()->getTypeSyntax();

	if (type_syntax) {
		slang::ast::ASTContext astCtx(*symbol.getParentScope(), slang::ast::LookupLocation::max);

		auto& compilation = symbol.getParentScope()->getCompilation();

		const_cast<T&>(symbol).setType(compilation.getType(*type_syntax, astCtx));
	}
}

void xviv::visitor::HierarchyBuilder::handle(const slang::ast::NetSymbol& net) {
	if (m_current_container == nullptr) {
		visitDefault(net);
		return;
	}

	if (m_current_container->is_interface_block()) {
		EvalTypes(net);
	}

	m_current_container->add_signal(*(const slang::ast::Symbol*)&net);
	
	if (!m_current_container->is_default_interface()) {
		m_internal_signal_array.push_back(net);
	}
}

void xviv::visitor::HierarchyBuilder::handle(const slang::ast::VariableSymbol& variable) {
	if (m_current_container == nullptr) {
		visitDefault(variable);
		return;
	}

	if (m_current_container->is_interface_block()) {
		EvalTypes(variable);
	}

	m_current_container->add_signal(*(const slang::ast::Symbol*)&variable);
	
	if (!m_current_container->is_default_interface()) {
		m_internal_signal_array.push_back(variable);
	}
}

void xviv::visitor::HierarchyBuilder::handle(const slang::ast::PortSymbol& port) {
	if (m_current_container == nullptr) {
		visitDefault(port);
		return;
	}

	if (m_current_container->is_interface_block()) {
		EvalTypes(port);
	}

	if (port.direction == slang::ast::ArgumentDirection::Out || m_current_container->is_top()) {
		m_current_container->add_signal(*(const slang::ast::Symbol*)&port);

		if (m_current_container->is_top()) {
			m_top_port_array.push_back(&port);
		} else {
			if (!m_current_container->is_default_interface()) {
				m_internal_signal_array.push_back(port);
			}
		}
	}
}

void xviv::visitor::HierarchyBuilder::handle(const slang::ast::ParameterSymbol& param) {
	if (m_current_container == nullptr) {
		visitDefault(param);
		return;
	}

	if (m_current_container->is_interface_block()) {
		if (param.defaultValSyntax && param.getValue().bad()) {
			if (const auto* syntax = param.defaultValSyntax) {
				if (syntax->kind == slang::syntax::SyntaxKind::Declarator) {
					if (auto* expr_syntax = syntax->as<slang::syntax::DeclaratorSyntax>().initializer->expr.get()) {
						slang::ast::ASTContext ast_ctx(*param.getParentScope(), slang::ast::LookupLocation::max);
						slang::ast::EvalContext eval_ctx(ast_ctx);

						const_cast<slang::ast::ParameterSymbol&>(param).setValue(
							param.getParentScope()->getCompilation(),
							slang::ast::Expression::bind(*expr_syntax, ast_ctx).eval(eval_ctx),
							false
						);
					}
				}
			}
		}
	}

	if (param.isPortParam()) {
		m_current_container->add_parameter(param.name, param.getDeclaredType()->getTypeSyntax()->toString(), param.defaultValSyntax != nullptr ? param.defaultValSyntax->toString(): "");
	}
}


void xviv::visitor::HierarchyBuilder::handle(const slang::ast::InstanceSymbol& instance) {
	const auto& _type_name = instance.getDefinition().name;
	const auto& _name = instance.name;
	
	if (_name.empty() && instance.isInterface()) {
		return;
	}

	bool is_default_interface = (instance.isInterface() && (_type_name == _name));

	if (m_top_module == _name || isInsideTop() || is_default_interface) {
		if (m_default_interface_map.contains(_type_name) && is_default_interface) {
			return;
		}

		if (m_current_container != nullptr && !is_default_interface) {
			m_current_container->add_instantiation(_type_name, _name);
		}

		util::HierarchyArrayGuard _type_guard { m_type_hierarchy_array };
		m_type_hierarchy_array.emplace_back(_type_name);


		auto& container = get_container(_type_name, is_default_interface);

		if (is_default_interface) {
			// std::println(": {} -> |{}|", _type_name, _name);
		}

		if (instance.isInterface()) {
			container.mark_interface_block_flag();
		}

		if (isTopLevel()) {
			container.mark_top_level_flag();
		}

		if (isTop()) {
			m_has_top = true;
			container.mark_top();
		}

		util::PointerGuard _container_guard { m_current_container };
		m_current_container = &container;

		visitDefault(instance);
	}
}


void xviv::visitor::HierarchyBuilder::handle(const slang::ast::GenerateBlockArraySymbol& genblk_array) {
	if (m_current_container == nullptr) {
		visitDefault(genblk_array);
		return;
	}

	util::PointerGuard _container_guard { m_current_container };

	if (!genblk_array.name.empty()) {
		auto& container = m_current_container->get_block_container(genblk_array.asSymbol());

		container.mark_block_flag();
		container.mark_block_array_flag();

		m_current_container = &container;
	}

	visitDefault(genblk_array);
}

void xviv::visitor::HierarchyBuilder::handle(const slang::ast::GenerateBlockSymbol& genblk) {
	if (m_current_container == nullptr) {
		visitDefault(genblk);
		return;
	}

	if (m_current_container->is_block_array()) {
		m_genblk_array_map[genblk.getHierarchicalParent()->asSymbol().getHierarchicalPath()].push_back(genblk.arrayIndex->as<uint32_t>().value());
	}

	util::PointerGuard _container_guard { m_current_container };
	if (!genblk.name.empty()) {
		auto& container = m_current_container->get_block_container(genblk.asSymbol());

		container.mark_block_flag();

		m_current_container = &container;
	}

	visitDefault(genblk);
}

void xviv::visitor::HierarchyBuilder::handle(const slang::ast::ModportSymbol& modport_symbol) {
	if (m_current_container == nullptr) {
		visitDefault(modport_symbol);
		return;
	}

	util::PointerGuard _container_guard { m_current_container };

	if (!modport_symbol.name.empty()) {
		auto& container = m_current_container->get_modport_block_container(modport_symbol.asSymbol());

		container.mark_block_flag();
		container.mark_modport_block_flag();

		m_current_container = &container;
	}

	visitDefault(modport_symbol);
}

void xviv::visitor::HierarchyBuilder::handle(const slang::ast::SubroutineSymbol& subroutine) {
	return;
}

bool xviv::visitor::HierarchyBuilder::has_top() {
	return m_has_top;
}
