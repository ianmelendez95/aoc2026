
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

char i2c(integer in_integer) {
  switch (in_integer) {
  case 0:
    return 'r';
  case 1:
    return 'o';
  case 2:
    return 'y';
  case 3:
    return 'g';
  case 4:
    return 'b';
  case 5:
    return 'v';
  default:
    throw std::runtime_error(std::format("Unrecognized val: {}", in_integer));
  }
}

integer c2i(char in_char) {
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

  std::array<integer, 6> val_counts{};

  char next_char{};
  while (file_stream >> next_char) {
    ++val_counts.at(c2i(next_char));
  }

  // integer prev_val{char2integer('r')}; // start at 'r'
  integer cur_val{c2i('r')};
  integer steps{};
  while (true) {
    integer next_val{-1};

    for (integer jump = 6; jump > 0; jump--) {
      integer next_candidate = (cur_val + jump) % 6;
      if (val_counts.at(next_candidate) == 0) {
        continue;
      }

      --val_counts.at(next_candidate);
      next_val = next_candidate;
      break;
    }

    if (next_val == -1) {
      // no counts left, so we're done
      break;
    }

    integer diff = next_val - cur_val;
    integer this_steps{};
    if (diff > 0) {
      this_steps += diff;
    } else {
      this_steps += 6 + diff;
    }

    steps += this_steps;

    // std::cout << std::format(
    //     "{} -> {}: diff={} this_steps={} steps={}",
    //     i2c(cur_val),
    //     i2c(next_val),
    //     diff,
    //     this_steps,
    //     steps
    // ) << std::endl;

    cur_val = next_val;
  }

  std::cout << std::endl << "Result: " << steps << std::endl;
}
