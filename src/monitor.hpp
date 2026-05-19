#pragma once

#include "generator/header_generator.hpp"
#include "slang/ast/Symbol.h"
#include "visitor/hierarchy_builder.hpp"
#include <string_view>
#include <unordered_map>

namespace xviv {
	class MonitorWriter {
	private:
		std::string_view m_top_module = {};
		visitor::HierarchyBuilder m_builder = {};
		
		std::unordered_map<std::string, uint32_t> m_signal_map = {};

	public:
		MonitorWriter(std::string_view top_module);

		void visit(const slang::ast::Symbol& root);

		void write_header(const std::string& work_dir, const std::string& filepath);
		void write_wrapper(const std::string& filepath);
	};
}