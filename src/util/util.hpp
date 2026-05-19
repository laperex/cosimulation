#include <string>
#include <vector>

namespace xviv::util {
	std::string join_string(const std::vector<std::string>& string_array, const std::string& seperator);

	void write_file(const std::string& filename, const char* content);
	void write_file(const std::string& filename, std::string content);
}