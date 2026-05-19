#pragma once

#include "../core/symbol_container.hpp"
#include "slang/ast/ASTVisitor.h"
#include "slang/ast/symbols/CompilationUnitSymbols.h"
#include "slang/ast/symbols/SubroutineSymbols.h"
#include <memory>
#include <unordered_map>

namespace xviv::visitor {
	class HierarchyBuilder: public slang::ast::ASTVisitor<HierarchyBuilder, true, true> {
		std::string_view m_top_module = {};

		std::vector<std::string_view> m_type_hierarchy_array = {};

		xviv::core::SymbolContainer* m_current_container = nullptr;
		xviv::core::ModuleMap m_module_map = {};
		xviv::core::DefaultInterfaceMap m_default_interface_map = {};
		xviv::core::InternalSignalInfoArray m_internal_signal_array = {};
		xviv::core::TopPortSignalInfoArray m_top_port_array = {};
		
		xviv::core::GenblkArrayMap m_genblk_array_map = {};
		
		bool m_has_top = false;

	private:
		bool isTop();
		bool isTopLevel();
		bool isInsideTop();
		xviv::core::SymbolContainer& get_container(std::string_view type, bool is_default_interface);

	public:
		HierarchyBuilder() {}
		HierarchyBuilder(std::string_view top_module):
			m_top_module(top_module) {}
		
		const xviv::core::ModuleMap& get_module_map() const;
		const xviv::core::DefaultInterfaceMap& get_default_interface_map() const;
		const xviv::core::InternalSignalInfoArray& get_internal_signal_info() const;
		const xviv::core::TopPortSignalInfoArray& get_top_port_info() const;
		const xviv::core::GenblkArrayMap& get_genblk_array_map() const;

		void handle(const slang::ast::ModportPortSymbol& modport_port_symbol);
		void handle(const slang::ast::InterfacePortSymbol& interface_port);
		void handle(const slang::ast::NetSymbol& net);
		void handle(const slang::ast::VariableSymbol& variable);
		void handle(const slang::ast::PortSymbol& port);
		void handle(const slang::ast::ParameterSymbol& param);

		void handle(const slang::ast::InstanceSymbol& instance);

		void handle(const slang::ast::GenerateBlockArraySymbol& genblk_array);
		void handle(const slang::ast::GenerateBlockSymbol& genblk);
		void handle(const slang::ast::ModportSymbol& modport_symbol);
		
		void handle(const slang::ast::SubroutineSymbol& subroutine);
		
		bool has_top();
	};
}