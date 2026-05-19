#include "slang/ast/SemanticFacts.h"
#include "slang/ast/Symbol.h"
#include "slang/ast/symbols/BlockSymbols.h"
#include "slang/ast/symbols/MemberSymbols.h"
#include "slang/ast/symbols/PortSymbols.h"
#include "slang/ast/symbols/VariableSymbols.h"
#include "slang/ast/types/AllTypes.h"
#include "wrapper_generator.hpp"
#include "code_formatter.hpp"
#include "code_templates.hpp"
#include "../core/symbol_container.hpp"
#include <algorithm>
#include <print>

xviv::generator::WrapperGenerator::WrapperGenerator(
	std::string_view top_module,
	const core::ModuleMap& module_map,
	const core::DefaultInterfaceMap& default_interface_map,
	const core::InternalSignalInfoArray& internal_signal_info_array,
	const core::TopPortSignalInfoArray& top_port_signal_info_array,
	std::unordered_map<std::string, uint32_t>& signal_map
):
	formatter(8192),
	m_module_map(module_map),
	m_default_interface_map(default_interface_map),
	m_internal_signal_info_array(internal_signal_info_array),
	m_top_port_signal_info_array(top_port_signal_info_array),
	m_top_module(top_module),
	m_signal_map(signal_map) {}
	

std::string xviv::generator::WrapperGenerator::generate() && {
	formatter.add_formatted_line(templates::monitor::kModuleBegin, m_top_module);

	std::string top_param_conn = "";
	std::string top_port_conn = "";

	generate_parameters(top_param_conn);

	std::string intf_inst = "";
	std::string internal_mon_assign = "";

	generate_ports(intf_inst, top_port_conn, internal_mon_assign);

	formatter.add_raw(templates::monitor::kSemicolon);
	formatter.add_newline();

	formatter.add_raw(intf_inst);

	{
		auto indent = formatter.push_indent();

		formatter.add_formatted_line(templates::monitor::kTopInst, m_top_module, top_param_conn, top_port_conn);
	}
	
	formatter.add_newline();
	formatter.add_raw(internal_mon_assign);

	formatter.add_raw(templates::monitor::kModuleEnd);
	formatter.add_newline();

	return std::move(formatter).result();
}

void xviv::generator::WrapperGenerator::generate_parameters(std::string& top_param_conn) {
	const auto& top_container = m_module_map.at(m_top_module);

	if (top_container->parameters().size()) {
		formatter.add_space();
		formatter.add_raw(templates::monitor::kParameterBracketIdentifier);
		formatter.add_line(templates::monitor::kBracketBegin);
		formatter.add_newline();

		{
			auto indent = formatter.push_indent();

			auto formatter_top_conn = formatter;
			formatter_top_conn.clear_string();
			formatter_top_conn.add_space();
			formatter_top_conn.add_raw(templates::monitor::kParameterBracketIdentifier);
			formatter_top_conn.add_line(templates::monitor::kBracketBegin);
			formatter_top_conn.add_newline();

			{
				auto top_port_conn_indent = formatter_top_conn.push_indent();

				for (const auto& [name, param_info]: top_container->parameters()) {
					formatter.add_formatted_line(templates::monitor::kParameterDecl, param_info.m_type_syntax, param_info.m_default_value_syntax);
					formatter_top_conn.add_formatted_line(templates::monitor::kParameterConnection, name);
				}

				formatter_top_conn.remove_trailing_comma();
			}

			formatter_top_conn.add_line(templates::monitor::kBracketEnd);

			top_param_conn = std::move(formatter_top_conn).result();

			formatter.remove_trailing_comma();
		}

		formatter.add_line(templates::monitor::kBracketEnd);
	}
}


template <class... Ts>
	struct Overloaded: Ts... { using Ts::operator()...; };
template <class... Ts>
	Overloaded(Ts...) -> Overloaded<Ts...>;

static void append_direction(xviv::generator::CodeFormatter& formatter, slang::ast::ArgumentDirection direction) {
	switch (direction) {
		case slang::ast::ArgumentDirection::In:
			formatter.add_formatted_line("input");
			break;

		case slang::ast::ArgumentDirection::Out:
			formatter.add_formatted_line("output");
			break;

		case slang::ast::ArgumentDirection::InOut:
			formatter.add_formatted_line("inout");
			break;

		case slang::ast::ArgumentDirection::Ref:
			break;
	}
}

void xviv::generator::WrapperGenerator::generate_ports(std::string& intf_inst, std::string& top_port_connection, std::string& assign) {
	const auto& top_container = m_module_map.at(m_top_module);

	const auto& int_port_map = top_container->interface_ports();

	if (m_top_port_signal_info_array.size() || int_port_map.size() || m_internal_signal_info_array.size()) {
		formatter.add_space();
		formatter.add_line(templates::monitor::kBracketBegin);
		formatter.add_newline();

		{
			auto indent = formatter.push_indent();

			auto formatter_top_conn = formatter;
			{
				formatter_top_conn.clear_string();
				auto formatter_intf_inst = formatter_top_conn;
				auto formatter_assign = formatter_top_conn;

				formatter_top_conn.add_space();
				formatter_top_conn.add_line(templates::monitor::kBracketBegin);
				formatter_top_conn.add_newline();

				auto top_port_conn_indent = formatter_top_conn.push_indent();

				int idx = 0;
				for (const auto& port_ptr: m_top_port_signal_info_array) {
					append_direction(formatter, port_ptr->direction);

					formatter.add_space();

					formatter.add_formatted_raw(templates::monitor::kPortTopPortDecl, port_ptr->getType().getCanonicalType().toString(), idx);
					formatter_top_conn.add_formatted_line(templates::monitor::kPortConnection, port_ptr->name, idx);

					// std::println("{{ \"{}\", {} }},", port_ptr->getHierarchicalPath(), idx);
					
					m_signal_map[port_ptr->getHierarchicalPath()] = idx;

					idx += 1;
				}

				for (const auto& [pname, int_info]: top_container->interface_ports()) {
					auto& mport_container = m_default_interface_map.at(int_info.get_interface_name())->blocks().at(int_info.get_modport_name());

					formatter_intf_inst.add_formatted_line(templates::monitor::kInterfaceInst, int_info.get_interface_name(), pname);
					formatter_intf_inst.add_newline();
					
					formatter_top_conn.add_formatted_line(templates::monitor::kIntPortConnection, pname, int_info.get_modport_name());

					for (auto& [name, info]: mport_container->internal_signals()) {
						const auto& mport_port = info.get_symbol_ptr_as<slang::ast::ModportPortSymbol>();
						append_direction(formatter, mport_port->direction);

						formatter.add_space();

						formatter.add_formatted_raw(templates::monitor::kIntTopPortDecl, mport_port->internalSymbol->getDeclaredType()->getType().getCanonicalType().toString(), idx);
						if (mport_port->direction == slang::ast::ArgumentDirection::In) {
							formatter_intf_inst.add_formatted_line(templates::monitor::kIntAssignPortStmtInput, pname, mport_port->internalSymbol->name, idx);
						} else {
							formatter_intf_inst.add_formatted_line(templates::monitor::kIntAssignPortStmtOutput, pname, mport_port->internalSymbol->name, idx);
						}

						//! can cause issues later on.
						//TODO: Sanitize -> pname
						// std::println("{{ \"{}.{}{}\", {} }},", m_top_module, pname, mport_port->internalSymbol->getHierarchicalPath().substr(int_info.get_interface_name().size()), idx);
						
						m_signal_map[std::format("{}.{}{}", m_top_module, pname, mport_port->internalSymbol->getHierarchicalPath().substr(int_info.get_interface_name().size()))] = idx;

						idx += 1;
					}
					
					formatter_intf_inst.add_newline();
				}

				for (const auto& port_sym: m_internal_signal_info_array) {
					std::visit(Overloaded{
						[&](std::reference_wrapper<const slang::ast::PortSymbol> ref) {
							const auto& sym = ref.get();
							
							auto& type = sym.getType().getCanonicalType();
							
							// if (!type.isUnpackedArray() && type.getBitstreamWidth() != 0 && !m_signal_map.contains(sym.getHierarchicalPath()) && sym.direction != slang::ast::ArgumentDirection::In) {
							// 	formatter.add_formatted_line(templates::monitor::kMonTopPortDecl, type.getBitstreamWidth() - 1, idx);
							// 	formatter_assign.add_formatted_line(templates::monitor::kMonAssignStmtOutput, idx, sym.getHierarchicalPath(), "port");
								
							// 	m_signal_map[sym.getHierarchicalPath()] = idx;

							// 	idx += 1;
							// }
						},
						[&](std::reference_wrapper<const slang::ast::VariableSymbol> ref) {
							const auto& sym = ref.get();
							
							auto& type = sym.getType().getCanonicalType();
							
							// if (!type.isUnpackedArray() && type.getBitstreamWidth() != 0 && !m_signal_map.contains(sym.getHierarchicalPath())) {
							// 	formatter.add_formatted_line(templates::monitor::kMonTopPortDecl, type.getBitstreamWidth() - 1, idx);
							// 	formatter_assign.add_formatted_line(templates::monitor::kMonAssignStmtOutput, idx, sym.getHierarchicalPath(), "var");
							// 	// std::println("{{ \"{}\", {} }},", sym.getHierarchicalPath(), idx);
								
							// 	m_signal_map[sym.getHierarchicalPath()] = idx;

							// 	idx += 1;
							// }
						},
						[&](std::reference_wrapper<const slang::ast::NetSymbol> ref) {
							const auto& sym = ref.get();
							
							// auto& type = sym.getType().getCanonicalType();

							// if (!type.isUnpackedArray() && type.getBitstreamWidth() != 0 && !m_signal_map.contains(sym.getHierarchicalPath())) {
							// 	formatter.add_formatted_line(templates::monitor::kMonTopPortDecl, type.getBitstreamWidth() - 1, idx);
							// 	formatter_assign.add_formatted_line(templates::monitor::kMonAssignStmtOutput, idx, sym.getHierarchicalPath(), "net");
							// 	// std::println("{{ \"{}\", {} }},", sym.getHierarchicalPath(), idx);

							// 	m_signal_map[sym.getHierarchicalPath()] = idx;

							// 	idx += 1;
							// }
						}
					}, port_sym);
				}

				formatter_top_conn.remove_trailing_comma();

				intf_inst = std::move(formatter_intf_inst).result();
				assign = std::move(formatter_assign).result();
			}
			formatter_top_conn.add_line(templates::monitor::kBracketEnd);

			top_port_connection = std::move(formatter_top_conn).result();

			formatter.remove_trailing_comma();
		}

		formatter.add_line(templates::monitor::kBracketEnd);
	}
}
