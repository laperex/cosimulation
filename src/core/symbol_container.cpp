#include "symbol_container.hpp"
#include "../util/sanitizer.hpp"

xviv::core::SymbolContainer& xviv::core::SymbolContainer::get_block_container(const slang::ast::Symbol& symbol) {
	if (!blocks_map.contains(symbol.name)) {
		add_block(symbol.name, symbol.getLexicalPath());
	}
	
	return *blocks_map[symbol.name];
}

void xviv::core::SymbolContainer::add_block(std::string_view name, std::string lexical_path) {
	blocks_map[name] = std::make_unique<core::SymbolContainer>(std::move(lexical_path));
}

void xviv::core::SymbolContainer::add_instantiation(std::string_view type, std::string_view name) {
	instantiations_map[name] = { type };
}

void xviv::core::SymbolContainer::add_parameter(std::string_view name, std::string type_string, std::string value_string) {
	parameters_map[name] = {
		.m_type_syntax = std::move(type_string),
		.m_default_value_syntax = std::move(value_string)
	};
}

bool xviv::core::SymbolContainer::is_modport_block() const {
	return flags.is_modport_block;
}

bool xviv::core::SymbolContainer::is_default_interface() const {
	return flags.is_default_interface;
}

void xviv::core::SymbolContainer::mark_modport_block_flag() {
	flags.is_modport_block = true;
}

void xviv::core::SymbolContainer::mark_default_interface() {
	flags.is_default_interface = true;
}

bool xviv::core::SymbolContainer::is_top() const {
	return flags.is_top;
}

bool xviv::core::SymbolContainer::is_interface_block() const {
	return flags.is_interface_block;
}

void xviv::core::SymbolContainer::mark_interface_block_flag() {
	flags.is_interface_block = true;
}

bool xviv::core::SymbolContainer::is_module_block() const {
	return flags.is_module_block;
}

void xviv::core::SymbolContainer::mark_module_block_flag() {
	flags.is_module_block = true;
}

bool xviv::core::SymbolContainer::is_top_level() const {
	return flags.is_top_level;
}

void xviv::core::SymbolContainer::mark_top_level_flag() {
	flags.is_top_level = true;
}

bool xviv::core::SymbolContainer::is_block_array() const {
	return flags.is_block_array;
}

void xviv::core::SymbolContainer::mark_block_array_flag() {
	flags.is_block_array = true;
}

bool xviv::core::SymbolContainer::is_block() const {
	return flags.is_block;
}

void xviv::core::SymbolContainer::mark_block_flag() {
	flags.is_block = true;
}

std::string_view xviv::core::SymbolContainer::type_name() const {
	return m_type_name;
}

std::string_view xviv::core::SymbolContainer::cpp_type_name() const {
	return m_cpp_type_name;
}

std::string_view xviv::core::SymbolContainer::vlog_type_name() const {
	return m_vlog_type_name;
}



void xviv::core::SymbolContainer::mark_top() {
	flags.is_top = true;
}

xviv::core::SymbolContainer::SymbolContainer(std::string name): m_type_name(std::move(name)) {
	sanitize_text();
}

xviv::core::SymbolContainer::SymbolContainer(std::string_view name): m_type_name(std::string(name)) {
	sanitize_text();
}

const xviv::core::SymbolContainer::InterfacePortMap& xviv::core::SymbolContainer::interface_ports() const {
	return interface_ports_map;
}

const xviv::core::SymbolContainer::ParameterMap& xviv::core::SymbolContainer::parameters() const {
	return parameters_map;
}

const xviv::core::SymbolContainer::SignalMap& xviv::core::SymbolContainer::internal_signals() const {
	return internal_signals_map;
}

const xviv::core::SymbolContainer::BlockMap& xviv::core::SymbolContainer::blocks() const {
	return blocks_map;
}

const xviv::core::SymbolContainer::InstantiationMap& xviv::core::SymbolContainer::instantiations() const {
	return instantiations_map;
}


xviv::core::SymbolContainer& xviv::core::SymbolContainer::get_modport_block_container(const slang::ast::Symbol& symbol) {
	if (!blocks_map.contains(symbol.name)) {
		add_block(symbol.name, std::string(symbol.name));
	}
	
	return *blocks_map[symbol.name];
}

void xviv::core::SymbolContainer::sanitize_text() {
	util::TextSanitizer sanitizer = { m_type_name };

	m_cpp_type_name = sanitizer.cpp_text;
	m_vlog_type_name = sanitizer.vlog_text;
}

void xviv::core::SymbolContainer::add_interface_port(std::string_view name, std::string_view interface_name, std::string_view modport_name) {
	interface_ports_map[name] = { interface_name, modport_name };
}

void xviv::core::SymbolContainer::add_signal(const slang::ast::Symbol& symbol) {
	internal_signals_map[symbol.name] = { symbol };
}
