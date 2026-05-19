#pragma once

#include <cstddef>
#include <format>
#include <iterator>
#include <string>
#include "../util/guards.hpp"

namespace xviv::generator {
	class CodeFormatter {
		std::string m_output = {};
		int m_indent = 0;

	public:
		CodeFormatter(size_t resource_size = 4096) {
			m_output.reserve(resource_size);
		}
	
		std::string indent() {
			return std::string(m_indent, '\t');
		}

		[[nodiscard]] util::IndentGuard push_indent(int amount = 1) {
			return { m_indent, amount };
		}

		void add_raw(std::string_view str) {
			m_output += str;
		}
		
		void add_line(std::string_view line) {
			std::format_to(std::back_inserter(m_output), "{}{}", indent(), line);
		}
		
		template <typename ...Args>
		void add_formatted_raw(std::string_view fmt, Args&&... args) {
			std::vformat_to(std::back_inserter(m_output), fmt, std::make_format_args(args...));
		}

		template <typename ...Args>
		void add_formatted_line(std::string_view fmt, Args&&... args) {
			m_output += indent();
			add_formatted_raw(fmt, args...);
		}

		void add_newline() {
			m_output += '\n';
		}
		
		void add_space() {
			m_output += ' ';
		}
		
		void clear_string() {
			m_output.clear();
		}
		
		void remove_trailing_comma() {
			int i = 0;
			for (i = 0; i < m_output.size(); i++) {
				if (m_output[m_output.size() - i - 1] == '\n') {
					continue;
				} else if (m_output[m_output.size() - i - 1] == ',') {
					m_output[m_output.size() - i - 1] = '\n';
					m_output.resize(m_output.size() - i);
					break;
				}
			}
		}

		[[nodiscard]] const std::string& view() const noexcept {
			return m_output;
		}

		[[nodiscard]] std::string result() && {
			return std::move(m_output);
		}
	};
}