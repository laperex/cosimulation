#include "xvivtty.hpp"
#include "monitor.hpp"
#include "slang/syntax/SyntaxTree.h"
#include "slang/ast/Compilation.h"
#include "slang/ast/ASTContext.h"
#include "slang/ast/ASTVisitor.h"
#include "slang/ast/symbols/InstanceSymbols.h"
#include "slang/diagnostics/DiagnosticClient.h"
#include "slang/diagnostics/Diagnostics.h"
#include "slang/diagnostics/TextDiagnosticClient.h"
#include "slang/driver/Driver.h"
#include "slang/syntax/AllSyntax.h"
#include "slang/syntax/SyntaxTree.h"
#include "slang/ast/Symbol.h"
#include "slang/ast/symbols/CompilationUnitSymbols.h"
#include "slang/ast/symbols/BlockSymbols.h"
#include "slang/syntax/SyntaxVisitor.h"
#include <filesystem>
#include <format>
#include <iostream>
#include <iterator>
#include <memory>
#include <slang/diagnostics/CompilationDiags.h>
#include <slang/diagnostics/DeclarationsDiags.h>
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <print>
#include <unordered_set>
#include <format>


void xviv::Runner::set_top_module(const std::string& top_module) {
	m_top_module = top_module;
}

void xviv::Runner::set_work_dir(const std::string& work_dir) {
	m_work_dir = std::filesystem::absolute(work_dir);
	
	m_monitor_header_filepath = std::format("{}/{}_monitor.h", m_work_dir, m_top_module);
	m_monitor_wrapper_filepath = std::format("{}/{}_wrapper.sv", m_work_dir, m_top_module);

	m_xsi_work_dir = std::format("{}/xvivtty/{}", m_work_dir, m_top_module);
	
	std::filesystem::create_directories(m_xsi_work_dir);
}

void xviv::Runner::preprocess(const std::vector<std::string_view>& fileset) {
	auto syntax_tree_or_error = slang::syntax::SyntaxTree::fromFiles(std::span<const std::string_view>(fileset));

	if (syntax_tree_or_error.has_value()) {
		m_syntax_tree = syntax_tree_or_error.value();
	} else {
		std::runtime_error("Error in SyntaxTree");
	}

	std::unordered_set<std::string_view> unique_set = {};

    for (const auto* member: m_syntax_tree->root().as<slang::syntax::CompilationUnitSyntax>().members) {
		std::string_view raw_path = m_syntax_tree->sourceManager().getFileName(member->sourceRange().start());

		if (unique_set.insert(raw_path).second && !raw_path.empty()) {
			m_fileset.push_back(std::filesystem::absolute(raw_path).string());
		}
    }
	
	// std::println("{}", m_fileset);
}

void xviv::Runner::disagnostics() {
	slang::DiagnosticEngine diag_engine(*m_compilation->getSourceManager());

	auto client = std::make_shared<slang::TextDiagnosticClient>();
	diag_engine.addClient(client);

	for (auto& diag: m_compilation->getAllDiagnostics()) {
		diag_engine.issue(diag);
	}
	
	std::cerr << client->getString();
}

void xviv::Runner::compile() {
	slang::ast::CompilationOptions options = {
		.topModules = { m_top_module }
	};

	m_compilation = std::make_shared<slang::ast::Compilation>(options);

	m_compilation->addSyntaxTree(m_syntax_tree);
}

static void run_command(const std::string_view& cmd) {
	std::println("run command: {}", cmd);
	auto output = system(cmd.data());

	if (output != 0) {
		throw std::runtime_error(std::format("Run Command Failed [Exit {}]: {}", output, cmd));
	}
}

void xviv::Runner::elaborate(const std::string& vivado_path, const std::string& timescale) {
	auto vivado_bin_path = std::filesystem::absolute(vivado_path) / "bin";

	std::string xelab = vivado_bin_path / "xelab";
	std::string xvlog = vivado_bin_path / "xvlog";
	std::string xsim = vivado_bin_path / "xsim";

	std::string xsim_lib = "xv_work";

	if (m_top_module.empty()) {
		throw std::runtime_error(std::format("Top is Undefined {}", m_top_module));
	}

	if (!std::filesystem::exists(vivado_bin_path)) {
		throw std::runtime_error(std::format("Path does not exist {}", vivado_bin_path.string()));
	}

	std::string glbl_file = std::filesystem::absolute(vivado_path) / "data" / "verilog" / "src" / "glbl.v";

	m_fileset.push_back(glbl_file);

	std::string fileset_string = {};
	for (const auto& file: m_fileset) {
		std::format_to(std::back_inserter(fileset_string), "{} ", file);
	}
	fileset_string += m_monitor_wrapper_filepath;

	run_command(
		std::format(
			"cd {0} && {1} -work {2} -sv -incr {3}",
			m_xsi_work_dir, xvlog, xsim_lib, fileset_string
		)
	);

	std::string wrapper_top = std::format("{}_monitor_wrapper", m_top_module);

	run_command(
		std::format(
			"cd {0} && {1} {2}.{3} {2}.glbl -L {2} -L unisims_ver -L unimacro_ver -L secureip -{4} {5} --debug {6} --incr --stats --mt 20 -s {7} -timescale {8}",
			m_xsi_work_dir, xelab, xsim_lib, wrapper_top, "dll", "", "wave", wrapper_top, timescale
		)
	);
}

void xviv::Runner::write_monitor() {
	MonitorWriter writer = { m_top_module };

	writer.visit(m_compilation->getRoot());

	writer.write_wrapper(m_monitor_wrapper_filepath);
	writer.write_header(m_xsi_work_dir, m_monitor_header_filepath);
}
