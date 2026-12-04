#include <algorithm>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <print>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {
bool check_instr_match(std::string_view code, std::span<char> instr) {
  size_t instr_idx{};
  for (size_t code_idx{}; code_idx < code.size(); code_idx++) {
    if (code.at(code_idx) != '?' && code.at(code_idx) != instr.at(instr_idx)) {
      return false;
    }

    instr_idx = (instr_idx + 1) % instr.size();
  }

  return true;
}

int min_instr(std::string_view code) {
  std::println("Checking code: {}", code);

  std::string instr{"ovyvo"};

  bool matches =
      check_instr_match(code, std::span<char>(instr.data(), instr.size()));

  std::println("Matches: {}", matches);

  return 0;
}
} // namespace

int main() {
  try {
    std::ifstream file_stream("day4/short.txt");
    // std::ifstream file_stream("day4/full.txt");

    std::string line{};
    while (std::getline(file_stream, line)) {
      min_instr(line);
    }

    std::cout << std::endl << "Result" << std::endl;
  } catch (std::exception e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
}
