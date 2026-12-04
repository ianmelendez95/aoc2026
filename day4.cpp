#include <algorithm>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

using std::deque;
using std::string_view;
using std::vector;

std::vector<char> choose_indexes(
    const std::vector<char> &choices, const std::vector<size_t> &indexes
) {
  std::vector<char> result(indexes.size(), choices.at(0));

  for (size_t index_i{}; index_i < indexes.size(); index_i++) {
    result.at(index_i) = choices.at(indexes.at(index_i));
  }

  return result;
}

bool incr_indexes(vector<size_t> &cur_idxs, size_t size) {
  for (auto &index_it : std::views::reverse(cur_idxs)) {
    if (++index_it < size) {
      return true;
    }

    // need to carry, so reset and continue the loop up
    index_it = 0;
  }

  return false; // idxs will be zeroed out
}

vector<char> uniq_chars(string_view code) {
  vector<char> chars{};
  for (auto c : code) {
    if (c != '?') {
      chars.push_back(c);
    }
  }

  return chars;
}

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

size_t min_instr(std::string_view code) {
  std::println("Checking code: {}", code);

  const std::vector<char> choices = uniq_chars(code);

  if (choices.empty()) {
    return 1;
  }

  for (size_t pattern_size{1}; pattern_size <= code.size(); pattern_size++) {
    std::vector<size_t> indexes(pattern_size);

    do { // NOLINT
      std::vector<char> pattern = choose_indexes(choices, indexes);
      // std::println("Checking pattern: {}", pattern);

      if (check_instr_match(code, pattern)) {
        std::println("Found a match!!!: {}", pattern);
        return pattern.size();
      }

    } while (incr_indexes(indexes, choices.size()));
  }

  return 0;
}
} // namespace

int main() {
  try {
    // std::ifstream file_stream("day4/short.txt");
    std::ifstream file_stream("day4/full.txt");

    std::string line{};
    size_t      total{};
    while (std::getline(file_stream, line)) {
      total += min_instr(line);
    }

    std::cout << std::endl << "Result: " << total << std::endl;
  } catch (std::exception e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
}
