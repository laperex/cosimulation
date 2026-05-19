cmake_minimum_required(VERSION 3.10.0)
project(xvivtty VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)

file(GLOB_RECURSE TARGET_SRC CONFIGURE_DEPENDS "src/*.cpp" "src/*.c")

add_executable(xvivtty ${TARGET_SRC})

include(FetchContent)
FetchContent_Declare(
	slang
	GIT_REPOSITORY https://github.com/MikePopoloski/slang.git
	GIT_SHALLOW ON
)

set(SLANG_INCLUDE_TESTS OFF CACHE BOOL "" FORCE)
set(SLANG_INCLUDE_TOOLS OFF CACHE BOOL "" FORCE)
set(SLANG_INCLUDE_PYLIB OFF CACHE BOOL "" FORCE)
set(SLANG_INCLUDE_DOCS OFF CACHE BOOL "" FORCE)
set(SLANG_USE_MIMALLOC ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(slang)

FetchContent_Declare(
	argparse
	GIT_REPOSITORY https://github.com/p-ranav/argparse.git
	GIT_TAG v3.1
)
FetchContent_MakeAvailable(argparse)

target_link_libraries(xvivtty PRIVATE slang::slang argparse::argparse)

enable_testing()

add_test(NAME TestHelp COMMAND xvivtty --help)