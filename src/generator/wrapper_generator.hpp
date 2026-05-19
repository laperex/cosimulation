#pragma once

#include "code_formatter.hpp"
#include "../core/type_info.hpp"

namespace xviv::generator {
	class WrapperGenerator {
		CodeFormatter formatter = {};

		const core::ModuleMap& m_module_map;
		const core::DefaultInterfaceMap& m_default_interface_map;
		const core::InternalSignalInfoArray& m_internal_signal_info_array;
		const core::TopPortSignalInfoArray& m_top_port_signal_info_array;
		std::string_view m_top_module;
		std::unordered_map<std::string, uint32_t>& m_signal_map;

	public:
		WrapperGenerator(
			std::string_view top_module,
			const core::ModuleMap& module_map,
			const core::DefaultInterfaceMap& default_interface,
			const core::InternalSignalInfoArray& internal_signal_info_array,
			const core::TopPortSignalInfoArray& top_port_signal_info_array,
			std::unordered_map<std::string, uint32_t>& signal_map
		);

		[[nodiscard]] std::string generate() &&;

	private:
		void generate_parameters(std::string& top_param_conn);
		void generate_ports(std::string& intf_inst, std::string& top_port_connection, std::string& assign);
	};
}