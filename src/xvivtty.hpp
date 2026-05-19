#pragma once

#include "slang/ast/Compilation.h"
#include "slang/syntax/SyntaxTree.h"
#include <memory>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

namespace xviv {
	class Runner {
		std::vector<std::string> m_fileset = {};

		std::shared_ptr<slang::syntax::SyntaxTree> m_syntax_tree = {};
		std::shared_ptr<slang::ast::Compilation> m_compilation = {};

		std::string m_top_module = {};
		std::string m_work_dir = {};
		std::string m_xsi_work_dir = {};

		std::string m_monitor_wrapper_filepath = {};
		std::string m_monitor_header_filepath = {};

	public:
		void set_top_module(const std::string& top_module);
		void set_work_dir(const std::string& work_dir);
	
		void preprocess(const std::vector<std::string_view>& fileset);
	
		void disagnostics();
		
		void compile();
		
		void elaborate(const std::string& vivado_path, const std::string& timescale = "1ns/1ps");
		
		void write_monitor();
	};
}