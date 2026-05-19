#pragma once

#include <algorithm>
#include <cctype>
#include <format>
#include <string>
#include <tuple>

namespace xviv::util {
	struct TextSanitizer {
		std::string cpp_text = {};
		std::string vlog_text = {};
	
		TextSanitizer(const std::string& text): cpp_text(text) {
			bool has_special_characters = false;
			
			for (int i = 0; i < text.size(); i++) {
				if (!std::isalnum(text[i]) && text[i] != '_') {
					has_special_characters = true;
					cpp_text[i] = '_';
				}
			}

			if (has_special_characters) {
				vlog_text = std::format("\\\\{} ", text);
			} else {
				vlog_text = text;
			}
		}
	};
}