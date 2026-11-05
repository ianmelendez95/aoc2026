cmake_minimum_required(VERSION 3.23)

project(aoc-2025)

add_executable(aoc)
target_sources(aoc
    PRIVATE
        main/main.cpp
)

target_link_libraries(aoc
    PRIVATE
        day1
)

add_library(day1)
target_sources(day1
    PRIVATE
        day1/day1.cpp
    
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            day1
        FILES
            day1/day1.hpp
)

