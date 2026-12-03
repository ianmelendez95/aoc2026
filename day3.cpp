
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <print>
#include <stdexcept>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
  std::ifstream file_stream("day3/short.txt");
  // std::ifstream file_stream("day2/full.txt");

  std::array<char, BUFSIZ> next_line{};
  while (file_stream.getline(next_line.data(), next_line.size())) {
    std::string_view line_view(next_line.data(), file_stream.gcount());
    std::println("Read line: {}", line_view);
  }

  std::cout << std::endl << "Result: " << "idk" << std::endl;
}
