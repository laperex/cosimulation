// #include "code_formatter.hpp"
// #include <format>
// #include <iterator>

// xviv::generator::CodeFormatter::CodeFormatter(size_t resource_size) {
// 	m_output.reserve(resource_size);
// }

// std::string xviv::generator::CodeFormatter::indent() {
// 	return std::string(m_indent, '\t');
// }

// [[nodiscard]] xviv::util::IndentGuard xviv::generator::CodeFormatter::push_indent(int amount) {
// 	return { m_indent, amount };
// }

// void xviv::generator::CodeFormatter::add_raw(std::string_view str) {
// 	m_output += str;
// }

// void xviv::generator::CodeFormatter::add_line(std::string_view line) {
// 	std::format_to(std::back_inserter(m_output), "{}{}", indent(), line);
// }

// template <typename ...Args>
// void xviv::generator::CodeFormatter::add_formatted_raw(std::string_view fmt, Args&&... args) {
// 	std::vformat_to(std::back_inserter(m_output), fmt, std::make_format_args(args...));
// }

// template <typename ...Args>
// void xviv::generator::CodeFormatter::add_formatted_line(std::string_view fmt, Args&&... args) {
// 	m_output += indent();
// 	add_formatted_raw(fmt, args...);
// }

// void xviv::generator::CodeFormatter::add_newline() {
// 	m_output += '\n';
// }

// void xviv::generator::CodeFormatter::add_space() {
// 	m_output += ' ';
// }

// void xviv::generator::CodeFormatter::clear_string() {
// 	m_output.clear();
// }

// void xviv::generator::CodeFormatter::remove_trailing_comma() {
// 	int i = 0;
// 	for (i = 0; i < m_output.size(); i++) {
// 		if (m_output[m_output.size() - i - 1] == '\n') {
// 			continue;
// 		} else if (m_output[m_output.size() - i - 1] == ',') {
// 			m_output[m_output.size() - i - 1] = '\n';
// 			m_output.resize(m_output.size() - i);
// 			break;
// 		}
// 	}
// }

// [[nodiscard]] const std::string& xviv::generator::CodeFormatter::view() const noexcept {
// 	return m_output;
// }

// [[nodiscard]] std::string xviv::generator::CodeFormatter::result() && {
// 	return std::move(m_output);
// }