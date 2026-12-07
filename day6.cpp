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

using graph = std::unordered_map<int, std::unordered_set<int>>;

graph parse_graph(Parser &parser) {
  graph graph{};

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

int check_visiting_middle(paths corner_paths, graph graph) {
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

int find_middle(graph graph) {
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

} // namespace

int main(int argc, char **argv) {
  try {
    Parser      parser{read_input(argc, argv)};
    const graph graph = parse_graph(parser);

    // for (auto node : graph) {
    //   std::println("{}=>{}", node.first, node.second);
    // }

    int middle = find_middle(graph);
    std::cout << std::endl << "Result: " << middle << std::endl;
  } catch (std::runtime_error e) {
    std::cerr << e.what() << std::endl;
    return 1;
  } catch (...) {
    return 1;
  }
}
