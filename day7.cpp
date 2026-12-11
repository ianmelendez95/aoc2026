#include <Eigen/Dense>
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

using Eigen::MatrixXd;
using Eigen::VectorXd;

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

using int_pair_t = std::pair<int, int>;

// enum class DirType {
//   At,
//   From,
//   Between,
// };

struct AtDir {
  // DirType type{DirType::At};
  // std::string loc;
  int_pair_t coord;
};

struct FromDir {
  // DirType type{DirType::From};
  // std::string loc;
  int_pair_t  dist;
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
// NOLINTNEXTLINE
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
using loc_dirs_map = std::unordered_map<std::string, std::vector<Dir>>;

void insert_dir(
    loc_dirs_map     &loc_dirs,
    const std::string loc,
    Dir               dir
) {
  if (loc_dirs.contains(loc)) {
    loc_dirs.at(loc).emplace_back(std::move(dir));
  } else {
    loc_dirs.emplace(loc, std::vector<Dir>{std::move(dir)});
  }
}

loc_dirs_map parse_dirs(Parser &parser) {
  loc_dirs_map loc_dirs;

  while (parser) {
    std::string loc = parser.word();

    parser.string(" is ");

    if (parser.try_string("at ")) {
      int x = parser.integer();
      parser.character(',');
      int y = parser.integer();
      insert_dir(
          loc_dirs,
          loc,
          AtDir{
              .coord = {x, y},
          }
      );
    } else if (parser.try_string("between ")) {
      std::string loc1 = parser.word();
      parser.string(" and ");
      std::string loc2 = parser.word();
      insert_dir(
          loc_dirs,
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

      insert_dir(
          loc_dirs,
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

template <typename K, typename V> using map_t = std::unordered_map<K, V>;

struct matrix {
  std::vector<std::string> col_headers;
  MatrixXd                 matrix_data;
  VectorXd                 vector_data;

  void print() const {
    std::println("Matrix ({}x{})", matrix_data.rows(), matrix_data.cols());

    for (const auto &header : col_headers) {
      std::print("{:>8} ", header);
    }
    std::println();

    for (long row_i{}; row_i < matrix_data.rows(); row_i++) {
      for (long col_i{}; col_i < matrix_data.cols(); col_i++) {
        std::print("{:8} ", matrix_data(row_i, col_i));
      }
      std::println(" | {}", vector_data(row_i));
      std::println();
    }

    // std::cout << "--- Headers --- " << std::endl;
    // std::println("{}", col_headers);

    // std::cout << "--- Matrix ---" << std::endl << matrix_data << std::endl;
    // std::cout << "--- Vector ---" << std::endl << vector_data << std::endl;
  }
};

using cell_value_t = std::pair<std::string, int>;
using row_t        = std::pair<std::vector<cell_value_t>, int>;

struct matrix_builder {

  std::unordered_set<std::string>                        cols;
  std::vector<std::pair<std::vector<cell_value_t>, int>> rows;

  void add_row(std::vector<cell_value_t> cell_values, int row_value) {
    rows.emplace_back(cell_values, row_value);

    for (const auto &cell : cell_values) {
      cols.emplace(cell.first);
    }
  }

  matrix build() {
    // assign the cols an index
    map_t<std::string, long> loc_indexes{};
    std::vector<std::string> col_headers(cols.size());
    {
      std::vector<std::string> sorted_locs(cols.begin(), cols.end());
      std::ranges::sort(sorted_locs);
      long col_i{};
      for (auto loc : sorted_locs) {
        loc_indexes.emplace(loc, col_i);
        col_headers.at(col_i) = loc;
        col_i++;
      }
    }

    // build the matrix with the above indexes
    const size_t n_rows_A = rows.size();
    const size_t n_cols_A = cols.size();

    auto mat_A =
        MatrixXd(static_cast<long>(n_rows_A), static_cast<long>(n_cols_A));
    auto vec_b = VectorXd(n_rows_A);
    mat_A.setZero();
    vec_b.setZero();

    long row_i{};
    for (auto [cells, row_value] : rows) {
      for (auto [loc, cell_value] : cells) {
        if (!loc_indexes.contains(loc)) {
          throw std::runtime_error(std::format("Unrecognized loc: {}", loc));
        }

        long col_i          = loc_indexes.at(loc);
        mat_A(row_i, col_i) = static_cast<double>(cell_value);
        vec_b(row_i)        = static_cast<double>(row_value);
      }

      row_i++;
    }

    return matrix{
        .col_headers = col_headers,
        .matrix_data = std::move(mat_A),
        .vector_data = std::move(vec_b),
    };
  }
};

std::optional<int_pair_t> find_loc(
    std::string                            loc,
    const loc_dirs_map                    &loc_dirs,
    const std::unordered_set<std::string> &visited_locs
) {
  if (!loc_dirs.contains(loc)) {
    throw std::runtime_error(std::format("Location has no direction: {}", loc));
  }

  if (visited_locs.contains(loc)) {
    return {};
  }

  for (const auto &dir : loc_dirs.at(loc)) {
    std::unordered_set<std::string> new_visited{visited_locs};
    new_visited.insert(loc);

    std::optional<int_pair_t> dir_loc = dir.visit(
        overloaded{
            [](const AtDir &at_instr) -> int_pair_t { return at_instr.coord; },
            [&loc_dirs, &new_visited](const FromDir &from_instr) -> int_pair_t {
              const std::optional<int_pair_t> from_coord =
                  find_loc(from_instr.locFrom, loc_dirs, new_visited);
              if (!from_coord) {
                return {};
              }

              const int_pair_t &dist = from_instr.dist;

              return {
                  (*from_coord).first + dist.first,
                  (*from_coord).second + dist.second,
              };
            },
            [&loc_dirs,
             &new_visited](const BetweenDir &between_instr) -> int_pair_t {
              const std::optional<int_pair_t> coord1 =
                  find_loc(between_instr.loc1, loc_dirs, new_visited);
              const std::optional<int_pair_t> coord2 =
                  find_loc(between_instr.loc2, loc_dirs, new_visited);

              if (!coord1 || !coord2) {
                return {};
              }

              return {
                  ((*coord1).first + (*coord2).first) / 2,
                  ((*coord1).second + (*coord2).second) / 2,
              };
            },
        }
    );

    if (dir_loc) {
      return dir_loc;
    }
  }

  return {};
}

void build_at_dir(
    matrix_builder    &mat_builder,
    const std::string &loc,
    const AtDir       &at_dir
) {
  std::vector<cell_value_t> cell_values_x{{loc + "_x", 1}};
  std::vector<cell_value_t> cell_values_y{{loc + "_y", 1}};

  mat_builder.add_row(cell_values_x, at_dir.coord.first);
  mat_builder.add_row(cell_values_y, at_dir.coord.second);
}

void build_from_dir(
    matrix_builder    &mat_builder,
    const std::string &loc,
    const FromDir     &from_dir
) {
  // loc = dist + locFrom
  // loc - locFrom = dist
  std::vector<cell_value_t> values_x{
      {loc + "_x", 1},
      {from_dir.locFrom + "_x", -1},
  };
  std::vector<cell_value_t> values_y{
      {loc + "_y", 1},
      {from_dir.locFrom + "_y", -1},
  };

  mat_builder.add_row(values_x, from_dir.dist.first);
  mat_builder.add_row(values_y, from_dir.dist.second);
}

void build_between_dir(
    matrix_builder    &mat_builder,
    const std::string &loc,
    const BetweenDir  &btw_dir
) {
  // loc = (1/2)loc1 + (1/2)loc2
  // loc - (1/2)loc1 - (1/2)loc2 = 0
  // 2*loc + (-1)*loc1 + (-1)loc2 = 0
  std::vector<cell_value_t> values_x{
      {loc + "_x", 2},
      {btw_dir.loc1 + "_x", -1},
      {btw_dir.loc2 + "_x", -1},
  };
  std::vector<cell_value_t> values_y{
      {loc + "_y", 2},
      {btw_dir.loc1 + "_y", -1},
      {btw_dir.loc2 + "_y", -1},
  };

  mat_builder.add_row(values_x, 0);
  mat_builder.add_row(values_y, 0);
}

matrix loc_matrix(const loc_dirs_map &loc_dirs) {
  matrix_builder mat_builder{};

  for (auto [loc, dirs] : loc_dirs) {
    for (const auto &dir : dirs) {
      dir.visit(
          overloaded{
              [&](const AtDir &at_dir) {
                build_at_dir(mat_builder, loc, at_dir);
              },
              [&](const FromDir &from_dir) {
                build_from_dir(mat_builder, loc, from_dir);
              },
              [&](const BetweenDir &between_dir) {
                build_between_dir(mat_builder, loc, between_dir);
              },
          }
      );
    }
  }

  return mat_builder.build();
}

} // namespace

int main(int argc, char **argv) {
  try {
    Parser parser{read_input(argc, argv)};

    std::println("--- Instructions ---");
    const loc_dirs_map dirs = parse_dirs(parser);
    for (const auto &dir : dirs) {
      std::println("{}", dir);
    }

    const matrix mat_and_vec = loc_matrix(dirs);
    mat_and_vec.print();

    // const std::optional<int_pair_t> result_coord =
    //     find_loc("SHOVEL", dirs, std::unordered_set<std::string>{});

    // if (!result_coord) {
    //   throw std::runtime_error("Could not find answer");
    // }

    // std::println("Result: {}", *result_coord);
  } catch (std::runtime_error e) {
    std::cerr << e.what() << std::endl;
    return 1;
  } catch (...) {
    return 1;
  }
}
