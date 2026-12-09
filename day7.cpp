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
#include <variant>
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

  return std::format("day7/{}.txt", argv[1]); // NOLINT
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

  std::string word() {
    std::string result = peek_word();
    pos += result.size();
    return result;
  }

  std::string peek_word() {
    if (eof() || !std::isalpha(m_input.at(pos))) { // NOLINT
      throw parse_error("Expected word");
    }

    size_t end_i{pos};
    for (; end_i < m_input.length(); end_i++) {
      if (!std::isalpha(m_input.at(end_i))) { // NOLINT
        break;
      }
    }

    std::string result = m_input.substr(pos, end_i - pos);
    return result;
  }

  int integer() {
    if (eof()) {
      throw parse_error("Expected integer");
    }

    size_t digits_start{pos};

    bool positive = true;
    if (m_input.at(digits_start) == '-') {
      positive = false;
      digits_start++;
    } else if (m_input.at(digits_start) == '+') {
      positive = true;
      digits_start++;
    }

    if (!std::isdigit(m_input.at(digits_start))) { // NOLINT
      throw parse_error("Expected integer");
    }

    size_t digits_end{digits_start};
    for (; digits_end < m_input.length(); digits_end++) {
      if (!std::isdigit(m_input.at(digits_end))) { // NOLINT
        break;
      }
    }

    int value{};

    // TODO: use from_chars to 'consume' all digits
    auto [ptr, ec] = std::from_chars(
        &m_input.at(digits_start), &m_input.at(digits_end), value
    );

    if (ec != std::errc{}) {
      throw parse_error("Couldn't parse integer");
    }

    pos = digits_end;

    return positive ? value : -value;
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
    return std::runtime_error(
        std::format(
            "Parse error at {}, {}: {}", msg, pos, m_input.subview(pos, 5)
        )
    );
  }

  explicit operator bool() { return !eof(); }

private:
  size_t pos = 0;

  std::string m_input;
};

using int_pair = std::pair<int, int>;

// enum class DirType {
//   At,
//   From,
//   Between,
// };

struct AtDir {
  // DirType type{DirType::At};
  // std::string loc;
  int_pair coord;
};

struct FromDir {
  // DirType type{DirType::From};
  // std::string loc;
  int_pair    dist;
  std::string locFrom;
  // std::string loc;
};

struct BetweenDir {
  // DirType type{DirType::Between};
  // std::string loc;
  std::string loc1;
  std::string loc2;
};

using Dir = std::variant<AtDir, FromDir, BetweenDir>;

template <class... Ts> struct overloaded : Ts... {
  using Ts::operator()...;
};
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

struct InstrLocGetter {
  template <typename T> const std::string &operator()(const T &instr) {
    return instr.loc;
  }
};

std::string dir2str(Dir dir) {
  return std::visit(
      overloaded{
          [](AtDir at_instr) { return std::format("at {}", at_instr.coord); },
          [](FromDir from_instr) {
            return std::format(
                "{} from {}", from_instr.dist, from_instr.locFrom
            );
          },
          [](BetweenDir between_instr) {
            return std::format(
                "between {} and {}", between_instr.loc1, between_instr.loc2
            );
          },
      },
      dir
  );
}

} // namespace

namespace std {
template <> struct formatter<Dir, char> {
  template <class ParseContext>
  constexpr ParseContext::iterator parse(ParseContext &ctx) {
    auto it = ctx.begin();
    if (it == ctx.end()) {
      return it;
    }

    if (*it != '}') {
      throw std::format_error("Can only format instr with {}");
    }

    return it;
  }

  template <class FmtContext>
  FmtContext::iterator format(Dir instr, FmtContext &ctx) const {
    return std::ranges::copy(dir2str(instr), ctx.out()).out;
  }
};
} // namespace std

namespace {
std::unordered_map<std::string, Dir> parse_dirs(Parser &parser) {
  std::unordered_map<std::string, Dir> loc_dirs;

  while (parser) {
    std::string loc = parser.word();
    if (loc_dirs.contains(loc)) {
      throw std::runtime_error(
          std::format("Duplicate direction for location: {}", loc)
      );
    }

    parser.string(" is ");

    if (parser.try_string("at ")) {
      int x = parser.integer();
      parser.character(',');
      int y = parser.integer();
      loc_dirs.emplace(
          loc,
          AtDir{
              .coord = {x, y},
          }
      );
    } else if (parser.try_string("between ")) {
      std::string loc1 = parser.word();
      parser.string(" and ");
      std::string loc2 = parser.word();
      loc_dirs.emplace(
          loc,
          BetweenDir{
              .loc1 = loc1,
              .loc2 = loc2,
          }
      );
    } else {
      int dist_x = parser.integer();
      parser.character(',');
      int dist_y = parser.integer();

      parser.string(" from ");
      std::string locFrom = parser.word();

      loc_dirs.emplace(
          loc,
          FromDir{
              .dist    = {dist_x, dist_y},
              .locFrom = locFrom,
          }
      );
    }

    parser.skip_space();
  }

  return loc_dirs;
}

void find_loc(
    std::string                                              loc,
    const std::unordered_map<std::string, std::vector<Dir>> &loc_instrs
) {}

int_pair find_loc(
    std::string loc, const std::unordered_map<std::string, Dir> &loc_dirs
) {
  if (!loc_dirs.contains(loc)) {
    throw std::runtime_error(std::format("Location has no direction: {}", loc));
  }

  const Dir &loc_dir = loc_dirs.at(loc);
  return loc_dir.visit(
      overloaded{
          [](const AtDir &at_instr) -> int_pair { return at_instr.coord; },
          [&loc_dirs](const FromDir &from_instr) -> int_pair {
            const int_pair  from_coord = find_loc(from_instr.locFrom, loc_dirs);
            const int_pair &dist       = from_instr.dist;

            return {
                from_coord.first + dist.first, from_coord.second + dist.second
            };
          },
          [&loc_dirs](const BetweenDir &between_instr) -> int_pair {
            const int_pair coord1 = find_loc(between_instr.loc1, loc_dirs);
            const int_pair coord2 = find_loc(between_instr.loc2, loc_dirs);

            return {
                (coord1.first + coord2.first) / 2,
                (coord1.second + coord2.second) / 2,
            };
          },
      }
  );
}

} // namespace

int main(int argc, char **argv) {
  try {
    Parser parser{read_input(argc, argv)};

    std::println("--- Instructions ---");
    std::unordered_map<std::string, Dir> instrs = parse_dirs(parser);
    for (auto instr : instrs) {
      std::println("{}", instr);
    }

    const int_pair shovel_coord = find_loc("SHOVEL", instrs);

    std::println("Result: {}", shovel_coord);
  } catch (std::runtime_error e) {
    std::cerr << e.what() << std::endl;
    return 1;
  } catch (...) {
    return 1;
  }
}
