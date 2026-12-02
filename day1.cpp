#include <algorithm>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <utility>
#include <vector>

using count_pair_t = std::pair<uint32_t, uint32_t>;

int main() {
  std::ifstream file_stream("day1/full.txt");

  std::unordered_map<uint32_t, uint32_t> count_map{};
  uint32_t                               next_number{};
  while (file_stream >> next_number) {
    if (count_map.contains(next_number)) {
      count_map.at(next_number)++;
    } else {
      count_map.emplace(next_number, 1U);
    }
  }

  std::vector<count_pair_t> count_pairs(count_map.begin(), count_map.end());

  std::ranges::sort(
      count_pairs.begin(),
      count_pairs.end(),
      std::ranges::less(),
      [](count_pair_t count) { return count.second; }
  );

  uint32_t result = std::transform_reduce(
      count_pairs.begin(),
      count_pairs.begin() + 3,
      1U,
      std::multiplies<>(),
      [](count_pair_t count) { return count.first; }
  );

  std::cout << "Result: " << result << std::endl;
}
