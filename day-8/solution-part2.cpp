#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>

std::size_t triangle(std::size_t n) { return n * (n + 1) / 2; }

char char_at(const std::string &seed, std::size_t position) {
  while (position > seed.size()) {
    const std::size_t offset = position - seed.size();
    auto step =
        static_cast<std::size_t>(std::sqrt(2.0 * static_cast<double>(offset)));
    while (triangle(step) < offset) {
      step++;
    }
    while (triangle(step - 1) >= offset) {
      step--;
    }
    position = seed.size() + triangle(step) + step - position;
  }
  return seed[position - 1];
}

std::string read_field(std::istream &stream) {
  std::string line;
  std::getline(stream, line);
  return line.substr(line.find(':') + 2);
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  const std::string seed = read_field(file_stream);
  const std::size_t password_start = std::stoul(read_field(file_stream));
  const std::size_t password_length = std::stoul(read_field(file_stream));

  const std::size_t shifted_start = 100'000'000'000'000 + password_start;

  for (std::size_t i = 0; i < password_length; i++) {
    std::cout << char_at(seed, shifted_start + i);
  }

  std::cout << '\n';
}
