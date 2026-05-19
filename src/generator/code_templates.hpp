#pragma once

#include <string_view>

namespace xviv::generator::templates {
	namespace header {
		inline constexpr std::string_view kHeaderGuard = "#pragma once\n";
		inline constexpr std::string_view kIncludeTemp = "#include \"../sources/sim/xviv_controller.hpp\"\n";
		inline constexpr std::string_view kNamespaceBegin = "namespace xvivtty::sim {\n";
		inline constexpr std::string_view kNamespaceEnd = "}";

		inline constexpr std::string_view kStructBegin = "struct {}: Node {{\n";
		inline constexpr std::string_view kStructEnd = "}};\n";

		inline constexpr std::string_view kSignalMember =
			"Eval<Signal> {} = {{ this, \"{}\" }};\n";
		inline constexpr std::string_view kInstanceMember =
			"Eval<{}> {} = {{ this, \"{}\" }};\n";
		inline constexpr std::string_view kInterfacePortMember =
			"Eval<decltype({}::{})::type> {} = {{ this, \"{}\" }};\n";

		inline constexpr std::string_view kForwardDecl = "struct {};\n";

		// inline constexpr std::string_view kOpenBrace = "{";
		// inline constexpr std::string_view kEndBrace = "}}";
		inline constexpr std::string_view kTopConstructorDef =
			"{0}(xviv::xviv_handle& handle, const xviv::xsi_port_map& signal_map, const xviv::xsi_genblk_array_map& genblk_map): Node(\"{0}\", handle, signal_map, genblk_map) {{}}\n";
		// inline constexpr std::string_view kTopConstructorAssignHandle =
		// 	"this->m_handle = &handle;\n";
		// inline constexpr std::string_view kTopConstructorAssignMap =
		// 	"this->m_port_map = &map;\n";
			
		inline constexpr std::string_view kNodeConstructorUsage = "using Node::Node;\n\n";
	}

	namespace monitor {
		inline constexpr std::string_view kModuleBegin = "module {}_monitor_wrapper";
		inline constexpr std::string_view kSemicolon = ";";
		inline constexpr std::string_view kParameterBracketIdentifier = "#";
		inline constexpr std::string_view kBracketBegin = "(";
		inline constexpr std::string_view kBracketEnd = ")";
		inline constexpr std::string_view kModuleEnd = "endmodule";
		

		// inline constexpr std::string_view kInterfacePortConnection = ". \\{0} ( \\{0} ),\n";
		inline constexpr std::string_view kParameterConnection = ".{0} ({0}),\n";
		inline constexpr std::string_view kParameterDecl = "parameter {} {},\n";
		inline constexpr std::string_view kPortConnection = ". \\{} ( _top_{} ),\n";

		inline constexpr std::string_view kPortTopPortDecl = "{} _top_{},\n";

		inline constexpr std::string_view kIntPortConnection = ". \\{0} ( \\{0} .\\{1} ),\n";
		inline constexpr std::string_view kIntTopPortDecl = "{} _int_{},\n";
		inline constexpr std::string_view kIntAssignPortStmtInput = "assign \\{0} .\\{1} = _int_{2} ;\n";
		inline constexpr std::string_view kIntAssignPortStmtOutput = "assign _int_{2} = \\{0} .\\{1} ;\n";

		inline constexpr std::string_view kMonTopPortDecl = "output [{}: 0] _mon_{},\n";
		inline constexpr std::string_view kMonAssignStmtOutput = "assign _mon_{} = u_{} ; // {}\n";

		inline constexpr std::string_view kInterfaceInst = "{} #() \\{} ();\n";
		inline constexpr std::string_view kTopInst = "{0} {1} u_{0} {2};\n";
	}
}