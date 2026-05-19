#pragma once

#include "slang/ast/Symbol.h"
#include "slang/ast/symbols/PortSymbols.h"
#include "slang/ast/symbols/VariableSymbols.h"
// #include "symbol_container.hpp"
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace xviv::core {
	class SymbolContainer;
	
	class InterfacePortInfo {
		std::string_view m_interface_name = {};
		std::string_view m_modport_name = {};

	public:
		InterfacePortInfo() {}
		InterfacePortInfo(std::string_view interface_name, std::string_view modport_name):	
			m_interface_name(interface_name), m_modport_name(modport_name) {}

		std::string_view get_interface_name() const {
			return m_interface_name;
		};
		
		std::string_view get_modport_name() const {
			return m_modport_name;
		};
	};

	struct ParameterInfo {
		std::string m_type_syntax;
    	std::string m_default_value_syntax;
	};

	class SignalInfo {
		const slang::ast::Symbol* m_signal_ptr = {};

	public:
		SignalInfo() {}
		
		template <typename T>
		SignalInfo(const T& symbol):
			m_signal_ptr(static_cast<decltype(m_signal_ptr)>(&symbol)) {}

		[[nodiscard]] const slang::ast::Symbol* get_symbol_ptr() const {
			return m_signal_ptr;
		};

		template <typename T>
		[[nodiscard]] const T* get_symbol_ptr_as() const {
			return static_cast<const T*>(m_signal_ptr);
		};

		std::string_view get_name() const {
			return m_signal_ptr->name;
		}
	};

	using BlockInfo = std::unique_ptr<SymbolContainer>;
	using ModuleMap = std::unordered_map<std::string_view, std::unique_ptr<core::SymbolContainer>>;
	using DefaultInterfaceMap = ModuleMap;
	
	struct InstantiationInfo {
		std::string_view type = {};
	};

	using TopPortSignalInfoArray = std::vector<const slang::ast::PortSymbol*>;
	using InternalSignalInfoArray = std::vector<std::variant<
		std::reference_wrapper<const slang::ast::PortSymbol>,
		std::reference_wrapper<const slang::ast::VariableSymbol>,
		std::reference_wrapper<const slang::ast::NetSymbol>
	>>;

	using GenblkArrayMap = std::unordered_map<std::string, std::vector<uint32_t>>;
}