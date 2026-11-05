cmake_minimum_required(VERSION 3.23)

project(aoc-2025)

add_executable(aoc)
target_sources(aoc
    PRIVATE
        Main/Main.cpp
)

add_library(Day1)
target_sources(Day1
    PRIVATE
        Day1/Day1.cpp
    
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            Day1
        FILES
            Day1/Day1.hpp
)

target_link_libraries(aoc
    PRIVATE
        Day1
)

