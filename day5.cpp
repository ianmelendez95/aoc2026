#include <cctype>
#include <charconv>
#include <format>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <print>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {
std::ifstream open_input(int argc, char **argv) {
  // std::ifstream file_stream("day4/short.txt");
  if (argc < 1) {
    throw std::runtime_error("Missing arg");
  }

  // std::ifstream file_stream("day4/short.txt");
  std::string file_name = std::format("day5/{}.txt", argv[1]); // NOLINT

  // std::println("Reading file: {}", file_name);
  std::ifstream file_stream(file_name);

  return file_stream;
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
  Parser(std::string &&input) : m_input(std::move(input)) {}

  bool eof() { return pos == m_input.length(); }

  int integer() {
    if (!is_digit(m_input.at(pos))) {
      throw parse_error("Expected integer: pos={}");
    }

    size_t end_i = pos;
    for (size_t end_i = pos; end_i < m_input.length(); end_i++) {
      if (!is_digit(m_input.at(pos))) {
        break;
      }
    }

    const auto start_it = std::next(m_input.begin(), static_cast<long>(pos));
    int        value{};

    auto [ptr, ec] = std::from_chars(
        std::to_address(std::next(m_input.begin(), static_cast<long>(pos))),
        std::to_address(m_input.end()),
        value
    );

    if (ec != std::errc{}) {
      throw parse_error("Couldn't parse integer");
    }

    return value;
  }

  std::optional<char> digit() {
    const auto next = peek();
    if (next && static_cast<bool>(std::isdigit(*next))) {
      return pop();
    }

    return {};
  }

  std::optional<char> character(char c) {
    if (peek() != c) {
      return {};
    }

    return pop();
  }

  std::optional<char> pop() {
    if (pos < m_input.size()) {
      const char result = m_input.at(pos);
      skip(1);
      return result;
    }

    return {};
  }

  std::optional<char> peek() {
    if (pos < m_input.size()) {
      return m_input.at(pos);
    }

    return {};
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
    return std::runtime_error(std::format("Parse error: pos={} {}", pos, msg));
  }

private:
  size_t pos = 0;

  std::string m_input;
};

std::optional<Instr> read_instr(Parser &parser) {
  const std::optional<char> l_brace = parser.pop();
  if (l_brace != '[') {
    // eof
    return {};
  }

  const std::optional<char> first_char = parser.peek();
  if (!first_char) {
    throw std::runtime_error("Expected char after '['");
  }

  switch (*first_char) {
  case '*': {
    parser.skip(1);
    int value{};
    in_stream >> value;
    result.emplace_back(
        Instr{
            .type  = InstrType::Mul,
            .value = value,
        }
    );
    break;
  }
  case '/': {
    in_stream.ignore(1);
    int value{};
    in_stream >> value;
    result.emplace_back(
        Instr{
            .type  = InstrType::Div,
            .value = value,
        }
    );
    break;
  }
  case 'o': {
    in_stream.ignore(3); // assume oct, so ignore 'oct'
    result.emplace_back(
        Instr{
            .type = InstrType::Oct,
        }
    );
    break;
  }
  case 'b': {
    in_stream.ignore(4); // assume 'bksp', so ignore 'bksp'
    result.emplace_back(
        Instr{
            .type = InstrType::Bsp,
        }
    );
    break;
  }
  default: {
    int value{};
    in_stream >> value;
    int next_char = in_stream.peek();
    if (next_char == ']') {
      result.emplace_back(
          Instr{
              .type  = InstrType::App,
              .value = value,
          }
      );
    } else {
      in_stream.ignore(2); // assume '->'
      int valueTo{};
      in_stream >> valueTo;
      result.emplace_back(
          Instr{
              .type    = InstrType::Rep,
              .value   = value,
              .valueTo = valueTo,
          }
      );
    }
  }
  }
} // namespace

std::vector<Instr> read_instrs(std::ifstream &in_stream) {
  std::vector<Instr> result{};

  std::array<char, 512> read_buf{};
  while (!in_stream.eof()) {
    in_stream.ignore(1); // ignore the open bracket

    const int instr1 = in_stream.peek();
    switch (instr1) {
    case '*': {
      in_stream.ignore(1);
      int value{};
      in_stream >> value;
      result.emplace_back(
          Instr{
              .type  = InstrType::Mul,
              .value = value,
          }
      );
      break;
    }
    case '/': {
      in_stream.ignore(1);
      int value{};
      in_stream >> value;
      result.emplace_back(
          Instr{
              .type  = InstrType::Div,
              .value = value,
          }
      );
      break;
    }
    case 'o': {
      in_stream.ignore(3); // assume oct, so ignore 'oct'
      result.emplace_back(
          Instr{
              .type = InstrType::Oct,
          }
      );
      break;
    }
    case 'b': {
      in_stream.ignore(4); // assume 'bksp', so ignore 'bksp'
      result.emplace_back(
          Instr{
              .type = InstrType::Bsp,
          }
      );
      break;
    }
    default: {
      int value{};
      in_stream >> value;
      int next_char = in_stream.peek();
      if (next_char == ']') {
        result.emplace_back(
            Instr{
                .type  = InstrType::App,
                .value = value,
            }
        );
      } else {
        in_stream.ignore(2); // assume '->'
        int valueTo{};
        in_stream >> valueTo;
        result.emplace_back(
            Instr{
                .type    = InstrType::Rep,
                .value   = value,
                .valueTo = valueTo,
            }
        );
      }
    }
    } // end switch

    Instr read_instr = result.back();
    std::println("Read instruction: {}", instr2str(read_instr));

    in_stream.ignore(2);
  }

  return result;
} // namespace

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

int main(int argc, char **argv) {
  try {
    std::ifstream file_stream = open_input(argc, argv);

    std::vector<Instr> instrs = read_instrs(file_stream);

    std::println("Instructions: {}", instrs.at(0));

    // size_t total = min_instr(code);

    std::cout << std::endl << "Result: " << "idk" << std::endl;
  } catch (std::runtime_error e) {
    std::cerr << e.what() << std::endl;
    return 1;
  } catch (...) {
    return 1;
  }
}
