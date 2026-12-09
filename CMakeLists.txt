cmake_minimum_required(VERSION 3.23)

project(aoc-2026)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_EXPORT_COMPILE_COMMANDS true)
if(CMAKE_SYSTEM_NAME MATCHES "Darwin")
  message("Detected MacOS, using homebrew clang toolchain")
  set(LLVM_BIN_DIR /opt/homebrew/Cellar/llvm/23.1.6/bin)
  set(CMAKE_CXX_COMPILER ${LLVM_BIN_DIR}/clang++)
  set(CMAKE_CXX_CLANG_TIDY ${LLVM_BIN_DIR}/clang-tidy)
else()
  message("Using default clang")
  set(CMAKE_CXX_COMPILER clang++)
  set(CMAKE_CXX_CLANG_TIDY clang-tidy)
endif()

find_package(Eigen3 REQUIRED NO_MODULE)

# add_executable(day1)
# target_sources(day1
#     PUBLIC
#         day1.cpp
# )
# set_target_properties(day1 PROPERTIES RUNTIME_OUTPUT_DIRECTORY day1)

# file(COPY day1/short.txt DESTINATION day1/short.txt)
# file(COPY day1/full.txt  DESTINATION day1/full.txt)

# add_executable(day2)
# target_sources(day2
#     PUBLIC
#         day2.cpp
# )
# set_target_properties(day2 PROPERTIES RUNTIME_OUTPUT_DIRECTORY day2)

# file(COPY day2/short.txt DESTINATION day2/short.txt)
# # file(COPY day2/full.txt  DESTINATION day2/full.txt)

add_executable(day3)
target_sources(day3
    PUBLIC
        day3.cpp
)
set_target_properties(day3 PROPERTIES RUNTIME_OUTPUT_DIRECTORY day3)

add_executable(day4)
target_sources(day4
    PUBLIC
        day4.cpp
)
set_target_properties(day4 PROPERTIES RUNTIME_OUTPUT_DIRECTORY day4)

add_executable(day5)
target_sources(day5
    PUBLIC
        day5.cpp
)
set_target_properties(day5 PROPERTIES RUNTIME_OUTPUT_DIRECTORY day5)

add_executable(day6)
target_sources(day6
    PUBLIC
        day6.cpp
)
set_target_properties(day6 PROPERTIES RUNTIME_OUTPUT_DIRECTORY day6)

add_executable(day7)
target_sources(day7
    PUBLIC
        day7.cpp
)
set_target_properties(day7 PROPERTIES RUNTIME_OUTPUT_DIRECTORY day7)
target_link_libraries(day7 PUBLIC Eigen3::Eigen)
