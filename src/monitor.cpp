#include "monitor.hpp"
#include "generator/header_generator.hpp"
#include "generator/wrapper_generator.hpp"
#include "util/util.hpp"
#include <format>
#include <ostream>
#include <print>

xviv::MonitorWriter::MonitorWriter(std::string_view top_module):
	m_top_module(top_module),
	m_builder(top_module)
{
	
}

void xviv::MonitorWriter::visit(const slang::ast::Symbol& root) {
	root.visit(m_builder);
}

void xviv::MonitorWriter::write_header(const std::string& work_dir, const std::string& filepath) {
	assert(m_builder.has_top());
	
	std::string _text = generator::HeaderGenerator(
		m_builder.get_module_map(),
		m_builder.get_default_interface_map(),
		m_signal_map,
		m_builder.get_genblk_array_map()
	).generate(work_dir);
	
	util::write_file(filepath, _text);
}

void xviv::MonitorWriter::write_wrapper(const std::string& filepath) {
	assert(m_builder.has_top());

	std::string _text = generator::WrapperGenerator(
		m_top_module,
		m_builder.get_module_map(),
		m_builder.get_default_interface_map(),
		m_builder.get_internal_signal_info(),
		m_builder.get_top_port_info(),
		m_signal_map
	).generate();
	
	util::write_file(filepath, _text);
}
