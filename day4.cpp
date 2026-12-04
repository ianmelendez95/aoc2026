#include <algorithm>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <optional>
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

std::optional<std::string>
find_pattern(std::string_view code, size_t pattern_size) {
  std::string pattern(pattern_size, '?');

  // we try to build the pattern by 'picking' letters (or wildcards) that 'work'
  for (size_t pattern_idx{}; pattern_idx < pattern.size(); pattern_idx++) {
    // see if we need at most one char in this pattern slot

    // we check each position in the code corresponding to this pattern slot
    for (size_t code_idx{pattern_idx}; code_idx < code.size();
         code_idx += pattern_size) {
      // std::println("Checking index: p_i={} c_i={}", pattern_idx, code_idx);

      if (code.at(code_idx) == '?') {
        // always valid, and we can fill with whatever, so keep going
        continue;
      }

      if (pattern.at(pattern_idx) == code.at(code_idx)) {
        // already picked this letter, so it 'works', continue
        continue;
      }

      if (pattern.at(pattern_idx) == '?') {
        // we haven't picked a letter for this slot yet, so just put this one
        // std::println(
        //     "Encountered first letter: p_i={} c_i={} l={}",
        //     pattern_idx,
        //     code_idx,
        //     code.at(code_idx)
        // );
        pattern.at(pattern_idx) = code.at(code_idx);
        continue;
      }

      // is not a wildcard '?' and we already need a different letter here,
      // so can't use this pattern size
      // std::println(
      //     "Encountered second letter: p='{}' p_i={} c_i={} l={}",
      //     pattern,
      //     pattern_idx,
      //     code_idx,
      //     code.at(code_idx)
      // );
      return {};
    }
  }

  return pattern;
}

size_t min_instr(const std::string_view code) {
  std::println("Checking code: {}", code);

  for (size_t pattern_size{1}; pattern_size <= code.size(); pattern_size++) {
    std::optional<std::string> pattern = find_pattern(code, pattern_size);

    if (pattern) {
      std::println("Found working pattern!: {}", *pattern);
      return pattern->size();
    }

    // std::println("No pattern for length: {}", pattern_size);
  }

  throw std::invalid_argument(std::format("No pattern for code: {}", code));
}
} // namespace

int main(int argc, char **argv) {
  try {
    // std::println("Pattern: {}", *find_pattern("rgbrgbrgbr", 3)); return 1;

    // std::ifstream file_stream("day4/short.txt");
    if (argc < 1) {
      return 1;
    }

    // std::ifstream file_stream("day4/short.txt");
    std::string file_name = std::format("day4/{}.txt", argv[1]); // NOLINT
    std::println("Reading file: {}", file_name);
    std::ifstream file_stream(file_name);

    std::string line{};
    std::string code{};
    while (std::getline(file_stream, line)) {
      code += line;
    }

    size_t total = min_instr(code);

    std::cout << std::endl << "Result: " << total << std::endl;
  } catch (std::runtime_error e) {
    std::cerr << e.what() << std::endl;
    return 1;
  } catch (...) {
    return 1;
  }
}
