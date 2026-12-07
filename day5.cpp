#include <algorithm>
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

  return std::format("day5/{}.txt", argv[1]); // NOLINT
}

std::ifstream open_input(int argc, char **argv) {
  return std::ifstream(input_file(argc, argv));
}

std::string read_input(int argc, char **argv) {
  return read_file(input_file(argc, argv));
}

enum class InstrType {
  App,
  Mul,
  Div,
  Rep,
  Oct,
  Bsp,
};

struct Instr {
  InstrType type{};

  int value{};
  int valueTo{};
};

std::string instr2str(Instr instr) {
  switch (instr.type) {
  case InstrType::App: {
    return std::format("[{}]", instr.value);
  }
  case InstrType::Mul: {
    return std::format("[*{}]", instr.value);
  }
  case InstrType::Div: {
    return std::format("[/{}]", instr.value);
  }
  case InstrType::Rep: {
    return std::format("[{}->{}]", instr.value, instr.valueTo);
  }
  case InstrType::Oct: {
    return "[oct]";
  }
  case InstrType::Bsp: {
    return "[bksp]";
  }
  }
}

constexpr bool is_digit(char c) { return static_cast<bool>(std::isdigit(c)); }

class Parser {
public:
  explicit Parser(std::string &&input) : m_input(std::move(input)) {}

  bool eof() { return pos >= m_input.length(); }

  int integer() {
    if (eof() || !is_digit(m_input.at(pos))) {
      throw parse_error("Expected integer: pos={}");
    }

    size_t end_i{pos};
    for (; end_i < m_input.length(); end_i++) {
      if (!is_digit(m_input.at(end_i))) {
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

  bool try_character(char c) { return !eof() && m_input.at(pos) == c; }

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

Instr read_instr_body(Parser &parser) {
  switch (parser.peek()) {
  case '*': {
    parser.pop();
    int value = parser.integer();
    return Instr{
        .type  = InstrType::Mul,
        .value = value,
    };
    break;
  }
  case '/': {
    parser.pop();
    int value = parser.integer();
    return Instr{
        .type  = InstrType::Div,
        .value = value,
    };
    break;
  }
  case 'o': {
    parser.string("oct");
    return Instr{
        .type = InstrType::Oct,
    };
    break;
  }
  case 'b': {
    parser.string("bksp");
    return Instr{
        .type = InstrType::Bsp,
    };
    break;
  }
  default: {
    int value = parser.integer();

    if (parser.try_string("->")) {
      int valueTo = parser.integer();
      return Instr{
          .type    = InstrType::Rep,
          .value   = value,
          .valueTo = valueTo,
      };
    }

    return Instr{
        .type  = InstrType::App,
        .value = value,
    };
  }
  }
}

Instr read_instr(Parser &parser) {
  const std::optional<char> l_brace = parser.try_pop();
  if (l_brace != '[') {
    // eof
    return {};
  }

  const Instr instr = read_instr_body(parser);
  parser.character(']');
  parser.try_character(' '); // skip any whitespace
  return instr;
}

std::vector<Instr> read_instrs(Parser &parser) {
  std::vector<Instr> results{};
  while (parser) {
    parser.character('[');
    results.push_back(read_instr_body(parser));
    parser.character(']');
    parser.skip_space();
  }
  return results;
}

using digit_stack = std::vector<int>;

inline digit_stack int_to_digit_stack(int value, int base = 10) {
  digit_stack digit_stack{};
  digit_stack.reserve(10);

  int div   = value / base;
  int digit = value % base;
  for (; div > 0; digit = div % base, div = div / base) {
    digit_stack.emplace_back(digit);
  }

  digit_stack.emplace_back(digit);

  return digit_stack;
}

inline int digit_stack_to_int(const digit_stack &stack) {
  int result = 0;
  for (auto digit : std::ranges::reverse_view(stack)) {
    result = (result * 10) + digit;
  }
  return result;
}

inline int run_rep(
    int cur_value,
    int find_digit,
    int replace_digit
) {
  int result = 0;

  digit_stack digits = int_to_digit_stack(cur_value);
  for (auto &digit : digits) {
    if (digit == find_digit) {
      digit = replace_digit;
    }
  }

  return digit_stack_to_int(digits);
}

inline int to_oct(int cur_value) {
  return digit_stack_to_int(int_to_digit_stack(cur_value, 8));
}

inline int run_instr(int cur_value, const Instr &instr) {
  switch (instr.type) {
  case InstrType::App: {
    return (cur_value * 10) + instr.value;
  };
  case InstrType::Mul: {
    return cur_value * instr.value;
  }
  case InstrType::Div: {
    return cur_value / instr.value;
  }
  case InstrType::Rep: {
    return run_rep(cur_value, instr.value, instr.valueTo);
  }
  case InstrType::Oct: {
    return to_oct(cur_value);
  }
  case InstrType::Bsp: {
    return cur_value / 10;
  }
  }
}

} // namespace

namespace std {
template <> struct formatter<Instr, char> {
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
  FmtContext::iterator format(Instr instr, FmtContext &ctx) const {
    return std::ranges::copy(instr2str(instr), ctx.out()).out;
  }
};

} // namespace std

namespace {
int try_instrs(const std::vector<Instr> &instrs) {
  std::unordered_set<int> vals{};
  for (int i0 = 0; i0 <= instrs.size(); i0++) {
    for (int i1 = 0; i1 <= instrs.size(); i1++) {
      for (int i2 = 0; i2 <= instrs.size(); i2++) {
        int value{};
        if (i0 > 0) {
          Instr instr0 = instrs.at(i0 - 1);
          std::print(" {}={}>", value, instr0);
          value = run_instr(value, instr0);
          std::print("{}", value);
        }

        if (i1 > 0) {
          Instr instr1 = instrs.at(i1 - 1);
          std::print(" {}={}>", value, instr1);
          value = run_instr(value, instr1);
          std::print("{}", value);
        }

        if (i2 > 0) {
          Instr instr2 = instrs.at(i2 - 1);
          std::print(" {}={}>", value, instr2);
          value = run_instr(value, instr2);
          std::print("{}", value);
        }

        std::println(" ==> {}", value);
        vals.insert(value);
      }
    }
  }
  return std::accumulate(vals.begin(), vals.end(), 0);
}
} // namespace

int main(int argc, char **argv) {
  try {
    Parser parser{read_input(argc, argv)};

    std::vector<Instr> instrs = read_instrs(parser);

    std::println("Instructions: {}", instrs);

    // int value{};
    // for (auto instr : instrs) {
    //   int new_val = run_instr(value, instr);
    //   std::println("{}({}) => {}", instr, value, new_val);
    //   value = new_val;
    // }

    // try_instrs(instrs);

    // size_t total = min_instr(code);

    std::cout << std::endl << "Result: " << try_instrs(instrs) << std::endl;
  } catch (std::runtime_error e) {
    std::cerr << e.what() << std::endl;
    return 1;
  } catch (...) {
    return 1;
  }
}
