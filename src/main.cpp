#include <cassert>
#include <iostream>
#include <print>
#include "xvivtty.hpp"
#include <slang/diagnostics/CompilationDiags.h>
#include <slang/diagnostics/DeclarationsDiags.h>
#include <string>
#include <string_view>
#include <vector>
#include <argparse/argparse.hpp>

int main(int argc, char* argv[]) {
    argparse::ArgumentParser program("xvivtty_runner");

    program.add_argument("-t", "--top")
        .help("Set the top module name")
        .default_value(std::string("encryption32"));

    program.add_argument("-w", "--work-dir")
        .help("Set the working directory")
        .default_value(std::string("build"));

    program.add_argument("--vivado-path")
        .help("Path to the Vivado installation")
        .default_value(std::string("/opt/Xilinx/Vivado/2024.1/"));

    program.add_argument("files")
        .help("List of input files (.sv, .v). Defaults to standard fileset if empty.")
        .remaining();

    try {
        program.parse_args(argc, argv);
    } catch (const std::exception& err) {
        std::println(stderr, "Error: {}", err.what());
        std::cerr << program;
        return 1;
    }

    std::vector<std::string> file_args;
    if (program.is_used("files")) {
        file_args = program.get<std::vector<std::string>>("files");
    } else {
        file_args = {
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/cv_types.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/axi_types.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/axi_lite_slave.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/ip_rgb_to_hsv_stream.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/counter.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/cv_inrange.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/cv_rgb_to_hsv.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/ip_inrange_stream.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/systolic.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/ip_systolic.sv",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/sbox.v",
            "/home/laperex/Programming/xvivtty_cpp/sources/rtl/encryption32.v",
        };
    }

    std::vector<std::string_view> fileset;
    fileset.reserve(file_args.size());
    for (const auto& file: file_args) {
        fileset.push_back(file);
    }

    xviv::Runner runner = {};

    runner.set_top_module(program.get<std::string>("--top"));
    runner.set_work_dir(program.get<std::string>("--work-dir"));

    runner.preprocess(fileset);
    runner.compile();
    
    runner.write_monitor();
    runner.elaborate(program.get<std::string>("--vivado-path"));
    
    return 0;
}