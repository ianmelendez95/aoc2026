#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <stdexcept>

std::string read_file(const std::string &path) {
  std::ifstream file_stream(path, std::ios_base::binary);
  if (!file_stream) {
    throw std::runtime_error(std::format("Error opening file: {}", path));
  }

  std::string file_string(std::filesystem::file_size(path), '\0');
  if (!file_stream.read(file_string.data(), file_string.size())) {
    throw std::runtime_error(std::format("Error reading file: {}", path));
  }

  return file_string;
}

int main() { std::cout << read_file("day1/short.txt") << std::endl; }
