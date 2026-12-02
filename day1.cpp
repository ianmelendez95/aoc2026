#include <algorithm>
#include <fstream>
#include <iostream>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

// std::string read_file(const std::string &path) {
//   std::ifstream file_stream(path, std::ios_base::binary);
//   if (!file_stream) {
//     throw std::runtime_error(std::format("Error opening file: {}", path));
//   }

//   std::string file_string(std::filesystem::file_size(path), '\0');
//   if (!file_stream.read(file_string.data(), file_string.size())) {
//     throw std::runtime_error(std::format("Error reading file: {}", path));
//   }

//   return file_string;
// }

using count_pair_t = std::pair<uint32_t, uint32_t>;

static const std::string input_path("day1/full.txt");

void print_most_common_array(const std::array<uint16_t, 3> &arr) {
  std::cout << "[" << arr.at(0) << ", " << arr.at(1) << ", " << arr.at(2)
            << "]";
}

int main() {
  std::ifstream file_stream(input_path);

  // std::array<uint16_t, 1000> counts{};
  // counts.fill(0U);

  std::unordered_map<uint32_t, uint32_t> count_map{};
  uint32_t                               next_number{};
  while (file_stream >> next_number) {
    // std::cout << "Read number: " << next_number << std::endl;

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

  uint32_t result = std::get<0>(count_pairs.at(0))
                    * std::get<0>(count_pairs.at(1))
                    * std::get<0>(count_pairs.at(2));

  std::cout << "Result: " << result << std::endl;

  // for (auto count_pair : count_pairs) {
  //   std::cout << std::get<0>(count_pair) << ": " << std::get<1>(count_pair)
  //             << std::endl;
  // }
}
