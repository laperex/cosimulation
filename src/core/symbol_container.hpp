#pragma once

#include "slang/ast/Symbol.h"
#include "type_info.hpp"
#include <string_view>
#include <unordered_map>

namespace xviv::core {
	class SymbolContainer {
		using InterfacePortMap = std::unordered_map<std::string_view, InterfacePortInfo>;
		using ParameterMap = std::unordered_map<std::string_view, ParameterInfo>;
		using SignalMap = std::unordered_map<std::string_view, SignalInfo>;
		using BlockMap = std::unordered_map<std::string_view, BlockInfo>;
		using InstantiationMap = std::unordered_map<std::string_view, InstantiationInfo>;

		InterfacePortMap interface_ports_map = {};
		ParameterMap parameters_map = {};

		BlockMap blocks_map = {};

		SignalMap internal_signals_map = {};
		InstantiationMap instantiations_map = {};

		std::string m_type_name = {};
		std::string m_cpp_type_name = {};
		std::string m_vlog_type_name = {};

		struct Flags {
			bool is_block = false;
			bool is_block_array = false;
			bool is_top = false;
			bool is_top_level = false;
			bool is_module_block = false;
			bool is_interface_block = false;
			bool is_modport_block = false;
			bool is_default_interface = false;
		} flags = {};

	public:
		SymbolContainer(std::string name);
		SymbolContainer(std::string_view name);

		[[nodiscard]] const InterfacePortMap& interface_ports() const;
		[[nodiscard]] const ParameterMap& parameters() const;
		[[nodiscard]] const SignalMap& internal_signals() const;
		[[nodiscard]] const BlockMap& blocks() const;
		[[nodiscard]] const InstantiationMap& instantiations() const;

		std::string_view type_name() const;
		std::string_view cpp_type_name() const;
		std::string_view vlog_type_name() const;

		void mark_top();
		void mark_block_flag();
		void mark_block_array_flag();
		void mark_top_level_flag();
		void mark_module_block_flag();
		void mark_interface_block_flag();
		void mark_modport_block_flag();
		void mark_default_interface();

		bool is_top() const;
		bool is_block() const;
		bool is_block_array() const;
		bool is_top_level() const;
		bool is_module_block() const;
		bool is_interface_block() const;
		bool is_modport_block() const;
		bool is_default_interface() const;

		void add_instantiation(std::string_view type, std::string_view name);
		void add_parameter(std::string_view name, std::string type_string, std::string value_string);
		void add_block(std::string_view name, std::string lexical_path);
		void add_interface_port(std::string_view name, std::string_view interface_name, std::string_view modport_name);
		void add_signal(const slang::ast::Symbol& symbol);

		[[nodiscard]] SymbolContainer& get_block_container(const slang::ast::Symbol& symbol);
		[[nodiscard]] SymbolContainer& get_modport_block_container(const slang::ast::Symbol& symbol);
	
	private:
		void sanitize_text();
	};
}