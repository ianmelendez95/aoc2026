
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
  std::ifstream file_stream("day2/short.txt");

  char next_char{};
  while (file_stream >> next_char) {
    std::cout << "next char: " << next_char << std::endl;
  }
}
