cmake_minimum_required(VERSION 3.23)

project(aoc-2026)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS true)
if(CMAKE_SYSTEM_NAME MATCHES "Darwin")
  set(CMAKE_CXX_COMPILER /opt/homebrew/Cellar/llvm/23.1.6/bin/clang++)
else()
  set(CMAKE_CXX_COMPILER clang++)
endif()
set(CMAKE_CXX_CLANG_TIDY clang-tidy)

add_executable(day1)
target_sources(day1
    PUBLIC
        day1.cpp
)
set_target_properties(day1 PROPERTIES RUNTIME_OUTPUT_DIRECTORY day1)

file(COPY day1/short.txt DESTINATION day1/short.txt)
file(COPY day1/full.txt DESTINATION day1/full.txt)

