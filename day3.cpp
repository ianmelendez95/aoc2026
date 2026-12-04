
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <print>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

using Coord = std::pair<int, int>;
using Vec   = Coord;

Vec vec_from_to(const Coord &from, const Coord &to) {
  return Coord{
      to.first - from.first,
      to.second - from.second,
  };
}

Vec add_vec(const Coord &coord, const Vec &vec) {
  return Coord{coord.first + vec.first, coord.second + vec.second};
}

/**
 * [r c] => [c -r]
 */
Vec rotate_vec(const Vec &vec) { return Vec{vec.second, -vec.first}; }

struct CoordHashFn {
  std::size_t operator()(const Coord &coord) const noexcept {
    std::size_t h_first  = std::hash<int>{}(coord.first);
    std::size_t h_second = std::hash<int>{}(coord.second);
    return h_first ^ (h_second << 1U);
  }
};

std::vector<Coord> read_tree_coords(std::ifstream &file_stream) {
  std::vector<Coord> tree_coords;

  int                    line_idx{};
  std::array<char, 4096> line_buf{};
  while (file_stream.getline(line_buf.data(), line_buf.size())) {
    std::string_view line_view(line_buf.data(), file_stream.gcount());

    for (int col_idx{}; col_idx < line_view.size(); col_idx++) {
      if (line_view.at(col_idx) == '#') {
        tree_coords.emplace_back(line_idx, col_idx);
      }
    }

    line_idx++;
  }

  return std::move(tree_coords);
}

int count_squares(const std::vector<Coord> &tree_coords) {
  std::unordered_set<Coord, CoordHashFn> tree_set{
      tree_coords.begin(), tree_coords.end()
  };

  int squares{};
  for (auto tl : tree_coords) {
    for (auto tr : tree_coords) {
      if (tl == tr) {
        continue;
      }

      const Vec tl_to_tr = vec_from_to(tl, tr);

      if (tl_to_tr.first <= 0 || tl_to_tr.second < 0) {
        // is not to to the right and/or down, so we're not interested
        continue;
      }

      const Vec   tr_to_br = rotate_vec(tl_to_tr);
      const Coord br       = add_vec(tr, tr_to_br);

      // std::println("Checking br: tl={} tr={} br={}", tl, tr, br);

      if (!tree_set.contains(br)) {
        continue;
      }

      const Vec   br_to_bl = rotate_vec(tr_to_br);
      const Coord bl       = add_vec(br, br_to_bl);
      // std::println("Checking br: tl={} tr={} br={} bl={}", tl, tr, br, bl);
      if (!tree_set.contains(bl)) {
        continue;
      }

      std::println("Found square!: tl={} tr={} br={} bl={}", tl, tr, br, bl);

      squares++;
    }
  }

  return squares;
}

} // namespace

int main() {
  try {
    // std::ifstream file_stream("day3/short.txt");
    std::ifstream file_stream("day3/full.txt");

    std::vector<Coord> tree_coords = read_tree_coords(file_stream);
    int                squares     = count_squares(tree_coords);

    std::cout << std::endl << "Result: " << squares << std::endl;
  } catch (std::exception e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
}
