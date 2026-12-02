#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <utility>
#include <vector>

using count_pair_t = std::pair<uint32_t, uint32_t>;

static const std::string input_path("day1/full.txt");

int main() {
  std::ifstream file_stream(input_path);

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

  std::sort(
      count_pairs.begin(),
      count_pairs.end(),
      [](count_pair_t c1, count_pair_t c2) -> bool {
        return std::get<1>(c1) < std::get<1>(c2);
      }
  );

  uint32_t result = std::transform_reduce(
      count_pairs.begin(),
      count_pairs.begin() + 3,
      1U,
      std::multiplies<uint32_t>(),
      [](count_pair_t p) { return std::get<0>(p); }
  );

  std::cout << "Result: " << result << std::endl;
}
