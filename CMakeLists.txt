cmake_minimum_required(VERSION 3.23)

project(aoc-2026)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS true)
set(CMAKE_CXX_COMPILER /opt/homebrew/Cellar/llvm/23.1.6/bin/clang++)

add_executable(aoc)
target_sources(aoc
    PUBLIC
        day1/day1.cpp
)

