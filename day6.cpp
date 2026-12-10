#include <algorithm>
#include <cassert>
#include <cctype>
#include <charconv>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <memory>
#include <numeric>
#include <optional>
#include <print>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {
std::string read_file(const std::string &file_path) {
  const auto f_size = std::filesystem::file_size(file_path);

  std::ifstream f_stream{file_path, std::ios_base::binary};
  std::string   str(f_size, '\0');

  f_stream.read(str.data(), static_cast<std::streamsize>(f_size));

  return str;
}

std::string input_file(int argc, char **argv) {
  if (argc < 2) {
    throw std::runtime_error("Missing arg");
  }

  return std::format("day6/{}.txt", argv[1]); // NOLINT
}

std::ifstream open_input(int argc, char **argv) {
  return std::ifstream(input_file(argc, argv));
}

std::string read_input(int argc, char **argv) {
  return read_file(input_file(argc, argv));
}

class Parser {
public:
  explicit Parser(std::string &&input) : m_input(std::move(input)) {}

  bool eof() { return pos >= m_input.length(); }

  int integer() {
    if (eof() || !std::isdigit(m_input.at(pos))) { // NOLINT
      throw parse_error("Expected integer: pos={}");
    }

    size_t end_i{pos};
    for (; end_i < m_input.length(); end_i++) {
      if (!std::isdigit(m_input.at(end_i))) { // NOLINT
        break;
      }
    }

    int value{};

    // TODO: use from_chars to 'consume' all digits
    auto [ptr, ec] =
        std::from_chars(&m_input.at(pos), &m_input.at(end_i), value);

    if (ec != std::errc{}) {
      throw parse_error("Couldn't parse integer");
    }

    pos = end_i;

    return value;
  }

  bool skip_space() {
    if (eof()) {
      return false;
    }

    size_t end_i{pos};
    for (; end_i < m_input.size() && std::isspace(m_input.at(end_i)); // NOLINT
         end_i++) {
    }

    if (end_i == pos) {
      // no spaces found
      return false;
    }

    pos = end_i;
    return true;
  }

  void string(std::string_view str) {
    if (eof() || !try_string(str)) {
      throw parse_error(std::format("Expected string '{}'", str));
    }
  }

  bool try_string(std::string_view str) {
    if (eof()) {
      return false;
    }

    size_t end_i{pos};
    for (size_t str_i{}; str_i < str.size(); str_i++) {
      if (end_i >= m_input.size() || str.at(str_i) != m_input.at(end_i)) {
        // exhausted input, or next char doesn't match
        return false;
      }

      end_i++;
    }

    pos = end_i;

    return true;
  }

  constexpr void character(char c) {
    if (eof() || m_input.at(pos) != c) {
      throw parse_error(std::format("Expected char '{}'", c));
    }

    pos++;
  }

  bool try_character(char c) {
    if (eof() || m_input.at(pos) != c) {
      return false;
    }

    pos++;
    return true;
  }

  constexpr char pop() {
    if (eof()) {
      throw parse_error("Expected character");
    }

    const char result = m_input.at(pos);
    pos++;
    return result;
  }

  std::optional<char> try_pop() {
    if (eof()) {
      return {};
    }

    const char result = m_input.at(pos);
    pos++;
    return result;
  }

  char peek() {
    if (eof()) {
      throw parse_error("EOF, expected char");
    }

    return m_input.at(pos);
  }

  void skip(size_t n) {
    if (pos + n > m_input.size()) {
      throw std::runtime_error(
          std::format("Cannot take {} chars, end of input", n)
      );
    }

    pos += n;
  }

  std::runtime_error parse_error(std::string_view msg) {
    return std::runtime_error(std::format("Parse error, pos={}: {}", pos, msg));
  }

  explicit operator bool() { return !eof(); }

private:
  size_t pos = 0;

  std::string m_input;
};

using Graph = std::unordered_map<int, std::unordered_set<int>>;

Graph parse_graph(Parser &parser) {
  Graph graph{};

  while (parser) {
    int start = parser.integer();
    parser.character('-');

    std::unordered_set<int> nexts{parser.integer()};
    while (parser.try_character(',')) {
      nexts.insert(parser.integer());
    }

    graph.insert({start, nexts});

    if (!parser.eof()) {
      parser.character('\n');
    }
  }

  // resolve adjacencies
  for (auto &node : graph) {
    for (int next : node.second) {
      if (graph.contains(next)) {
        graph.at(next).insert(node.first);
      } else {
        graph.insert({next, {node.first}});
      }
    }
  }

  return graph;
}

struct CornerPath {
  int                     corner;
  std::unordered_set<int> visited;
  std::unordered_set<int> next;
};

using paths = std::vector<CornerPath>;

int check_visiting_middle(paths corner_paths, Graph graph) {
  // check to see if they will all visit a common node (this will be the middle)
  for (int next : corner_paths.at(0).next) {
    {
      for (auto path : corner_paths) {
        if (!path.next.contains(next)) {
          // a path doesn't have this next, so keep looking at the nexts
          goto continue_next;
        }
      }

      // all of the paths have this 'next', so this is the middle!
      return next;
    }

  continue_next:
  }

  return -1;
}

void print_graph(Graph graph) {}

int find_middle(Graph graph) {
  // find the corners
  std::vector<CornerPath> corner_paths{};
  corner_paths.reserve(4);
  for (auto node : graph) {
    if (node.second.size() == 2) {
      corner_paths.push_back({
          .corner  = node.first,
          .visited = {node.first},
          .next    = {node.second},
      });
    }
  }
  assert(corner_paths.size() == 4);

  while (true) {
    int maybe_middle = check_visiting_middle(corner_paths, graph);
    if (maybe_middle != -1) {
      return maybe_middle;
    }

    // keep visiting
    for (auto &path : corner_paths) {
      std::unordered_set<int> new_next{};

      for (int next : path.next) {
        for (int next_node : graph.at(next)) {
          if (!path.visited.contains(next_node)) {
            path.visited.insert(next_node);
            new_next.insert(next_node);
          }
        }
      }

      path.next = new_next;

      std::println("{} => {}", path.corner, path.next);
    }

    std::println("----");
  }

  return -1;
}

using int_pair_t = std::pair<int, int>;

struct coord_hash {
  std::size_t operator()(const int_pair_t &coord) const noexcept {
    std::size_t h_first  = std::hash<int>{}(coord.first);
    std::size_t h_second = std::hash<int>{}(coord.second);
    return h_first ^ (h_second << 1U);
  }
};

using Grid      = std::unordered_map<int, int_pair_t>;
using coord_set = std::unordered_set<int_pair_t, coord_hash>;
using CoordPossibilities =
    std::unordered_map<int_pair_t, std::unordered_set<int>, coord_hash>;

inline std::array<int_pair_t, 4> adjacent_coords(const int_pair_t coord) {
  return std::array<int_pair_t, 4>{
      int_pair_t(coord.first + 1, coord.second),
      int_pair_t(coord.first, coord.second + 1),
      int_pair_t(coord.first - 1, coord.second),
      int_pair_t(coord.first, coord.second - 1),
  };
}

std::unordered_set<int> int_set_intersection(
    std::unordered_set<int> set1, std::unordered_set<int> set2
) {
  std::unordered_set<int> new_set{};
  for (int elem1 : set1) {
    if (set2.contains(elem1)) {
      new_set.insert(elem1);
    }
  }
  return new_set;
}

template <typename T>
inline void set_insert_all(
    std::unordered_set<T> &set, const std::unordered_set<T> &other_set
) {
  set.insert(other_set.begin(), other_set.end());
}

int_pair_t find_id_coord(Graph id_graph, int search_id) {
  CoordPossibilities possibilities{};

  // start with the guaranteed possibilities for the short input
  possibilities.insert({int_pair_t{11, 20}, {1}});
  possibilities.insert({int_pair_t{10, 22}, {2}});
  possibilities.insert({int_pair_t{12, 20}, {3}});

  // track the set of coords we are working on
  coord_set current_coords{}; // start at the known points
  for (auto coord : possibilities) {
    current_coords.insert(coord.first);
  }

  int iter = 0;
  while (!current_coords.empty()) {
    iter++;
    std::println("--------------");
    std::println("Iter {}", iter);
    for (auto possibility : possibilities) {
      std::println("{} => {}", possibility.first, possibility.second);
    }

    coord_set next_coords{};

    // figure out where we're going next
    for (int_pair_t current_coord : current_coords) {
      // all of the possible adjacent nodes for all of the possible
      // nodes of this coord
      std::unordered_set<int> adjacent_possible_ids{};
      for (int current_possible_id : possibilities.at(current_coord)) {
        set_insert_all(adjacent_possible_ids, id_graph.at(current_possible_id));
      }

      // for all of the adjacent coords, narrow the possible set
      // of nodes in those coords
      for (int_pair_t adjacent_coord : adjacent_coords(current_coord)) {
        // TODO: TEMPORARY CHEAT
        if (adjacent_coord.first < 10 || adjacent_coord.first > 12
            || adjacent_coord.second < 20 || adjacent_coord.second > 22) {
          continue;
        }

        if (!possibilities.contains(adjacent_coord)) {
          // have not visited, so can go there next,
          // and we simply initialize its 'possible' ids
          next_coords.insert(adjacent_coord);
          possibilities.emplace(adjacent_coord, adjacent_possible_ids);
        } else {
          // otherwise, resolve what the possible ids of this adjacent coordinate may be
          std::unordered_set<int> new_adjacent_coord_possible_ids =
              int_set_intersection(
                  possibilities.at(adjacent_coord), adjacent_possible_ids
              );

          if (new_adjacent_coord_possible_ids.size() == 1
              && *new_adjacent_coord_possible_ids.begin() == search_id) {
            return adjacent_coord;
          }

          possibilities.at(adjacent_coord) =
              std::move(new_adjacent_coord_possible_ids);
        }
      }
    }

    current_coords = std::move(next_coords);
  }

  throw std::runtime_error(
      "Exhausted while loop somehow (should be impossible)"
  );
}

} // namespace

// namespace std {
// template <> struct formatter<Coord, char> {
//   template <class ParseContext>
//   constexpr ParseContext::iterator parse(ParseContext &ctx) {
//     auto it = ctx.begin();
//     if (it == ctx.end()) {
//       return it;
//     }

//     if (*it != '}') {
//       throw std::format_error("Can only format instr with {}");
//     }

//     return it;
//   }

//   template <class FmtContext>
//   FmtContext::iterator format(Coord coord, FmtContext &ctx) const {
//     return std::ranges::copy(
//                std::format("({}, {})", coord.first, coord.second), ctx.out()
//     )
//         .out;
//   }
// };
// } // namespace std

int main(int argc, char **argv) {
  try {
    Parser      parser{read_input(argc, argv)};
    const Graph graph = parse_graph(parser);

    for (auto node : graph) {
      std::println("{}=>{}", node.first, node.second);
    }

    // int middle = find_middle(graph);
    int_pair_t coord = find_id_coord(graph, 7);
    std::println("Result: {}", coord);
  } catch (std::runtime_error e) {
    std::cerr << e.what() << std::endl;
    return 1;
  } catch (...) {
    return 1;
  }
}
