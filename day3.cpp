
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <print>
#include <stdexcept>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using coord_t = std::pair<int, int>;

struct HashCoord {
  std::size_t operator()(const coord_t &coord) const noexcept {
    std::size_t h_first  = std::hash<int>{}(coord.first);
    std::size_t h_second = std::hash<int>{}(coord.second);
    return h_first ^ (h_second << 1);
  }
};

std::vector<coord_t> read_tree_coords(std::ifstream &file_stream) {
  std::vector<coord_t> tree_coords;

  int                    line_idx{};
  std::array<char, 4096> line_buf{};
  while (file_stream.getline(line_buf.data(), line_buf.size())) {
    std::string_view line_view(line_buf.data(), file_stream.gcount());

    for (int col_idx{}; col_idx < line_view.size(); col_idx++) {
      if (line_view.at(col_idx) == '#') {
        tree_coords.emplace_back(line_idx, col_idx);
      }
    }

    std::println("Read line: {}", line_view);
    line_idx++;
  }

  return std::move(tree_coords);
}

int count_upright_squares(const std::vector<coord_t> &tree_coords) {
  int x_max = tree_coords.back().first;
  int y_max = tree_coords.back().second;

  std::unordered_set<std::pair<int, int>, HashCoord> tree_set{
      tree_coords.begin(), tree_coords.end()
  };

  int squares{};
  for (auto tl_coord : tree_coords) {
    std::println("Coord: {}", tl_coord);

    int tl_x = tl_coord.first;
    int tl_y = tl_coord.second;

    int tr_y = tl_coord.second;
    for (int tr_x{tl_x + 1}; tr_x <= x_max; tr_x++) {
      if (!tree_set.contains(std::pair{tr_x, tr_y})) {
        continue;
      }

      // we found a potential top right, so now look for a bottom left
      int bl_x = tl_x;                 // bottom-left x = top-left x
      int bl_y = tl_y + (tr_x - tl_x); // bottom-left y = top_left y + (top)
      if (!tree_set.contains(std::pair{bl_x, bl_y})) {
        continue;
      }

      // found bottom left, so just need to see if there's a bottom right
      if (tree_set.contains(std::pair{tr_x, bl_y})) {
        std::println(
            "Found a square: tl=({}, {}) tr=({}, {}) bl=({}, {}) br=({}, {})",
            tl_x,
            tl_y,
            tr_x,
            tr_y,
            bl_x,
            bl_y,
            tr_x,
            bl_y
        );

        squares++;
      }
    }
  }

  return squares;
}

int main() {
  std::ifstream file_stream("day3/short.txt");
  // std::ifstream file_stream("day3/full.txt");

  std::vector<coord_t> tree_coords = read_tree_coords(file_stream);
  int                  squares     = count_upright_squares(tree_coords);

  std::cout << std::endl << "Result: " << squares << std::endl;
}
