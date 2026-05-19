#pragma once

#include "../core/symbol_container.hpp"
#include "code_formatter.hpp"

namespace xviv::generator {
	class HeaderGenerator {
		CodeFormatter formatter = {};

		const core::ModuleMap& m_module_map;
		const core::DefaultInterfaceMap& m_default_interface_map;
		const std::unordered_map<std::string, uint32_t>& m_signal_map;
		const core::GenblkArrayMap& m_genblk_array_map;

	public:
		HeaderGenerator(
			const core::ModuleMap& module_map,
			const core::DefaultInterfaceMap& default_interface_map,
			const std::unordered_map<std::string, uint32_t>& signal_map,
			const core::GenblkArrayMap& genblk_array_map
		);
				
		[[nodiscard]] std::string generate(const std::string& xsi_work_dir) &&;

	private:
		void generate_forward_declarations();
		void generate_structures(std::string_view& top_module);
		void generate_container(const xviv::core::SymbolContainer& container);
	};
}