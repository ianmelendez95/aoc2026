
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

using integer = int64_t;

integer c2integer(char in_char) {
  switch (in_char) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  default:
    throw std::runtime_error(std::format("Unrecognized char: {}", in_char));
  }
}

int main() {
  // std::ifstream file_stream("day2/short.txt");
  std::ifstream file_stream("day2/full.txt");

  char prev_char{'r'};
  char cur_char{};

  integer prev_val{c2integer(prev_char)};
  integer cur_val{};
  integer steps{};

  while (file_stream >> cur_char) {
    cur_val = c2integer(cur_char);

    integer diff = cur_val - prev_val;
    integer this_steps{};
    if (diff > 0) {
      this_steps += diff;
    } else {
      this_steps += 6 + diff;
    }

    steps += this_steps;

    // std::cout << std::format(
    //     "{}({}) - {}({}) = {} => {}",
    //     prev_char,
    //     prev_val,
    //     cur_char,
    //     cur_val,
    //     diff,
    //     this_steps
    // ) << std::endl;

    prev_char = cur_char;
    prev_val  = cur_val;
  }

  std::cout << std::endl << "Result: " << steps << std::endl;
}
