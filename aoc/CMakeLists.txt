add_executable(aoc)
target_sources(aoc
    PRIVATE
        aoc.cpp
)

target_link_libraries(aoc
    PRIVATE
        day1
)
