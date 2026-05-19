#include "header_generator.hpp"
#include "code_templates.hpp"
#include "../util/sanitizer.hpp"
#include <cassert>
#include <format>
#include <print>
#include "code_templates.hpp"

xviv::generator::HeaderGenerator::HeaderGenerator(
	const core::ModuleMap& module_map,
	const core::DefaultInterfaceMap& default_interface_map,
	const std::unordered_map<std::string, uint32_t>& signal_map,
	const core::GenblkArrayMap& genblk_array_map
):
	formatter(8192),
	m_module_map(module_map),
	m_default_interface_map(default_interface_map),
	m_signal_map(signal_map),
	m_genblk_array_map(genblk_array_map) {}

std::string xviv::generator::HeaderGenerator::generate(const std::string& xsi_work_dir) && {
	formatter.add_raw(templates::header::kHeaderGuard);
	formatter.add_newline();
	formatter.add_raw(templates::header::kIncludeTemp);
	formatter.add_newline();
	formatter.add_raw(templates::header::kNamespaceBegin);

	std::string_view top_module = {};

	{
		auto indent = formatter.push_indent();

		generate_forward_declarations();

		formatter.add_newline();

		generate_structures(top_module);
	}

	formatter.add_raw(templates::header::kNamespaceEnd);

	formatter.add_newline();
	formatter.add_newline();

	formatter.add_formatted_line("template<>\n");
	formatter.add_formatted_line("inline xviv::Controller<xvivtty::sim::{}>::Controller():\n", top_module);
	{
		auto indent = formatter.push_indent();

		{
			formatter.add_formatted_line("signal_map({{");
		
			if (m_signal_map.size()) {
				formatter.add_newline();
				auto inner_indent = formatter.push_indent();
				
				for (const auto& [path, idx]: m_signal_map) {
					formatter.add_formatted_line("{{ R\"({})\", {} }},\n", path, idx);
				}
			}
			
			formatter.add_formatted_line("}}),\n");
			formatter.add_newline();
		}
		
		{
			formatter.add_formatted_line("genblk_array_map({{");
		
			if (m_signal_map.size()) {
				formatter.add_newline();
				auto inner_indent = formatter.push_indent();
				
				for (const auto& [path, idx_array]: m_genblk_array_map) {
					auto idx_array_str = std::format("{}", idx_array);
					formatter.add_formatted_line("{{ R\"({})\", {{{}}} }},\n", path, idx_array_str.substr(1,  idx_array_str.size() - 2));
				}
			}
			
			formatter.add_formatted_line("}}),\n");
			formatter.add_newline();
		}

		formatter.add_formatted_line("xsi_xsimk(\"{}/xsim.dir/{}_monitor_wrapper/xsimk.so\"),\n", xsi_work_dir, top_module);
		formatter.add_formatted_line("xsi_wdb(\"{}/waveform.wdb\"),\n", xsi_work_dir);
		formatter.add_formatted_line("xsi_dir(\"{}\"),\n", xsi_work_dir);

		formatter.add_formatted_line("m_top_module(get_handle(), signal_map, genblk_array_map)\n");
	}
	formatter.add_formatted_line("{{}}");

	return std::move(formatter).result();
}

void xviv::generator::HeaderGenerator::generate_forward_declarations() {
	for (auto& [type, container]: m_module_map) {
		formatter.add_formatted_line(templates::header::kForwardDecl, type);
	}
}

void xviv::generator::HeaderGenerator::generate_structures(std::string_view& top_module) {
	core::SymbolContainer* top_container = nullptr;

	for (const auto& [type, container]: m_module_map) {
		if (!container->is_top()) {
			generate_container(*container);
		} else {
			top_container = container.get();
		}
	}

	for (const auto& [type, container]: m_default_interface_map) {
		if (m_module_map.contains(type)) continue;

		generate_container(*container);
	}

	assert(top_container != nullptr);

	top_module = top_container->type_name();

	generate_container(*top_container);
}

void xviv::generator::HeaderGenerator::generate_container(const xviv::core::SymbolContainer& container) {
	formatter.add_formatted_line(templates::header::kStructBegin, container.cpp_type_name());
	{
		auto indent = formatter.push_indent();

		formatter.add_formatted_line(templates::header::kNodeConstructorUsage);

		for (const auto& [name, block_container]: container.blocks()) {
			generate_container(*block_container);

			auto block_cpp_type_name = block_container->cpp_type_name();

			auto [cpp_inst_name, vlog_inst_name] = util::TextSanitizer(std::string(name));

			formatter.add_formatted_line(templates::header::kInstanceMember, block_cpp_type_name, cpp_inst_name, vlog_inst_name);
			formatter.add_newline();
		}

		for (const auto& [name, instantiation_info]: container.instantiations()) {
			auto [cpp_inst_name, vlog_inst_name] = util::TextSanitizer(std::string(name));

			const auto& structure = m_module_map.at(instantiation_info.type);

			formatter.add_formatted_line(templates::header::kInstanceMember, structure->cpp_type_name(), cpp_inst_name, vlog_inst_name);
		}

		for (const auto& [name, _]: container.internal_signals()) {
			auto [cpp_inst_name, vlog_inst_name] = util::TextSanitizer(std::string(name));

			formatter.add_formatted_line(templates::header::kSignalMember, cpp_inst_name, vlog_inst_name);
		}

		if (container.is_top()) {
			for (const auto& [name, interface_info]: container.interface_ports()) {
				auto [cpp_inst_name, vlog_inst_name] = util::TextSanitizer(std::string(name));

				const auto& interface = m_default_interface_map.at(interface_info.get_interface_name());
				const auto& modport = interface->blocks().at(interface_info.get_modport_name());

				formatter.add_formatted_line(templates::header::kInterfacePortMember, interface->cpp_type_name(), modport->cpp_type_name(), cpp_inst_name, vlog_inst_name);
			}

			formatter.add_newline();

			formatter.add_formatted_line(templates::header::kTopConstructorDef, container.cpp_type_name());

			// formatter.add_space();
			// formatter.add_raw(templates::header::kOpenBrace);
			// formatter.add_newline();

			// {
			// 	auto indent = formatter.push_indent();
			// 	formatter.add_formatted_line(templates::header::kTopConstructorAssignHandle);
			// 	formatter.add_formatted_line(templates::header::kTopConstructorAssignMap);
			// }

			// formatter.add_formatted_line(templates::header::kEndBrace);

			formatter.add_newline();
		}
	}

	formatter.add_formatted_line(templates::header::kStructEnd);

	if (!container.is_top()) {
		formatter.add_newline();
	}
}

