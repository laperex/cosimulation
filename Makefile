# ==============================================================================
# Directory Setup
# ==============================================================================
BUILD_DIR               := $(abspath ./build)

VIVADO_PATH             := /opt/Xilinx/Vivado/2024.1
VIVADO_INC              := $(VIVADO_PATH)/data/xsim/include
VITIS_HLS_INC           := $(VITIS_HLS_PATH)/include

SLANG_ROOT     			:= ./lib/slang
SLANG_INC_DIR  			:= $(SLANG_ROOT)/include
SLANG_LIB_DIR  			:= $(SLANG_ROOT)/build/lib

# ==============================================================================
# C++ Configuration
# ==============================================================================
CLANGD_COMPILE_COMMANDS := $(BUILD_DIR)/compile_commands.json

CXX                     := g++
CXX_VERSION             := 23

CXX_FLAGS               := -std=c++$(CXX_VERSION)
CXX_FLAGS				+= -MMD -MP

CXX_FLAGS               += -I$(VITIS_HLS_INC)
CXX_FLAGS               += -I$(VIVADO_INC)
CXX_FLAGS               += -I$(SLANG_INC_DIR)
# CXX_FLAGS				+= -O2
# CXX_FLAGS				+= -g
CXX_FLAGS				+= -Wall
CXX_FLAGS				+= -Wextra
CXX_FLAGS				+= -Wpedantic

CXX_LDFLAGS            	:= -L$(SLANG_LIB_DIR)

CXX_LDLIBS            	:= -lsvlang
CXX_LDLIBS            	+= -lpthread
CXX_LDLIBS            	+= -ldl
CXX_LDLIBS            	+= -lstdc++fs
CXX_LDLIBS            	+= -lfmt
CXX_LDLIBS            	+= -lmimalloc
# CXX_LDLIBS            	+= -largparse


# Directory structure
CXX_BUILD_DIR           := $(BUILD_DIR)
CXX_BIN_DIR             := $(CXX_BUILD_DIR)

CXX_SRC_DIR             := ./src
CXX_SRC_FILES           := $(shell find $(CXX_SRC_DIR) -name "*.cpp")
CXX_SRC_FILES_SORTED    := $(sort $(CXX_SRC_FILES))

CXX_OBJ_DIR             := $(CXX_BUILD_DIR)/obj
CXX_OBJ_FILES           := $(patsubst $(CXX_SRC_DIR)/%.cpp, $(CXX_OBJ_DIR)/%.o, $(CXX_SRC_FILES))

CXX_FILESET             := $(CXX_BUILD_DIR)/cppfileset.f

CXX_DEP_FILES           := $(CXX_OBJ_FILES:.o=.d)
CXX_RUN_TARGET          := $(CXX_BIN_DIR)/xviv_compile

# ==============================================================================
# Phony Targets
# ==============================================================================
.PHONY: build run clean check-src-list configure

build: $(CXX_RUN_TARGET)

# Run target depends on the executable
run: $(CXX_RUN_TARGET)
	@echo "INFO: Launch Target - $@"
	@echo "---------------------"
	$(CXX_RUN_TARGET) -t ip_systolic

clean:
	@echo "INFO: Cleaning Build Artifacts"
	@rm -rf $(CXX_OBJ_DIR)
	@rm -f $(CXX_RUN_TARGET)
	@rm -f $(CLANGD_COMPILE_COMMANDS)
	@rm -f $(CXX_FILESET)
	@rm -f $(wildcard ./hs_err_pid*)
	@rm -f $(wildcard ./vivado*)
	@rm -f $(wildcard ./xelab*)
	@rm -f $(wildcard ./xvlog*)
	@rm -rf $(wildcard ./xsim*)
	@rm -rf ./NA

configure: $(CLANGD_COMPILE_COMMANDS)

# ==============================================================================
# Build Rules
# ==============================================================================

$(CXX_OBJ_DIR):
	mkdir -p $(CXX_OBJ_DIR)

$(CXX_BUILD_DIR):
	mkdir -p $(CXX_BUILD_DIR)

# ------------------------------------------------------------------------------
# 1. Compile C++ Objects
# ------------------------------------------------------------------------------
$(CXX_OBJ_DIR)/%.o: $(CXX_SRC_DIR)/%.cpp | $(CXX_OBJ_DIR)
	@echo "INFO: Generate C++ Object - $@"
	mkdir -p $(dir $@)
	$(CXX) $(CXX_FLAGS) -c $< -o $@

# ------------------------------------------------------------------------------
# 2. Link Executable
# ------------------------------------------------------------------------------
$(CXX_RUN_TARGET): $(CXX_OBJ_FILES) | $(CXX_BIN_DIR)
	@echo "INFO: Generate Run Target - $@"
	$(CXX) $(CXX_OBJ_FILES) -o $@ $(CXX_LDFLAGS) $(CXX_LDLIBS)

# ------------------------------------------------------------------------------
# 3. Helpers (File lists, clangd)
# ------------------------------------------------------------------------------

# Generate list of source files for change detection
$(CXX_FILESET): | $(BUILD_DIR)
	@echo "$(CXX_SRC_FILES_SORTED)" > $@.tmp
	@if [ ! -f $@ ] || ! cmp -s $@ $@.tmp; then \
		mv $@.tmp $@; \
		echo "[Make] Source file list changed. Updating marker."; \
	else \
		rm $@.tmp; \
	fi

# Generate compile_commands.json for clangd/LSP
$(CLANGD_COMPILE_COMMANDS): $(CXX_FILESET)
	@echo "INFO: Generated $@"
	intercept-build --cdb $@ $(MAKE) build

-include $(CXX_DEP_FILES)