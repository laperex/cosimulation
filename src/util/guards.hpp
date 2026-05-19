#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

namespace xviv::util {
	class HierarchyArrayGuard {
		using type = std::vector<std::string_view>;
		
		type& m_ptr;
		uint32_t m_val = {};

	public:
		HierarchyArrayGuard(type& ptr): m_ptr(ptr), m_val(ptr.size()) {}
		~HierarchyArrayGuard() {
			m_ptr.resize(m_val);
		}
	
		HierarchyArrayGuard(const HierarchyArrayGuard&) = delete;
		HierarchyArrayGuard& operator=(HierarchyArrayGuard&) = delete;
	};

	template <typename T> // RAII ptr reset on deletion
	class PointerGuard {
		using type = T*;
		
		type& m_ptr;
		type m_val = {};
	
	public:
		PointerGuard(type& ptr):
			m_ptr(ptr), m_val(ptr) {}

		void set(type val) {
			m_val = val;
		}

		~PointerGuard() {
			m_ptr = m_val;
		}

		PointerGuard(const PointerGuard&) = delete;
		PointerGuard& operator=(const PointerGuard&) = delete;
	};	

	class IndentGuard {
		int& m_depth;
		int m_amount;

	public:
		IndentGuard(int& depth, int amount = 1): m_depth(depth), m_amount(amount) {
			m_depth += m_amount;
		}
		
		~IndentGuard() {
			m_depth -= m_amount;
		}
		
		IndentGuard(const IndentGuard&) = delete;
		IndentGuard& operator=(const IndentGuard&) = delete;
	};

}