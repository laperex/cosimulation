#include "util.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <print>

std::string xviv::util::join_string(const std::vector<std::string>& string_array, const std::string& seperator) {
	std::string _string = "";

	for (int i = 0; i < string_array.size(); i++) {
		_string += string_array[i];

		if (i != string_array.size() - 1) {
			_string += seperator;
		}
	}

	return _string;
}

void xviv::util::write_file(const std::string& filename, const char* content) {
	std::ofstream output_file(filename, std::ios::out);

	if (!output_file) {
		throw std::runtime_error(std::format("unable to open file for writing: {}", filename));
	}

	output_file << content;
	
	output_file.close();
}

void xviv::util::write_file(const std::string& filename, std::string content) {
	write_file(filename, content.c_str());
	
}
