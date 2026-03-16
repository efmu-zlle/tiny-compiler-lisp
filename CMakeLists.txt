cmake_minimum_required(VERSION 3.14)
project(TinyCompiler C CXX)

set(CMAKE_CXX_STANDARD 14)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

add_library(compiler_lib src/compiler.c)
target_include_directories(compiler_lib PUBLIC include)

add_executable(tiny_compiler src/main.c)
target_link_libraries(tiny_compiler compiler_lib)

enable_testing()
add_subdirectory(tests)
