#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>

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

  std::string seed = read_field(file_stream);
  const std::size_t password_start = std::stoul(read_field(file_stream)) - 1;
  const std::size_t password_length = std::stoul(read_field(file_stream));

  const std::size_t password_end = password_start + password_length;
  for (std::size_t step = 1; seed.size() < password_end; step++) {
    for (std::size_t offset = 0; offset < step; offset++) {
      seed.push_back(seed[2 * step - 2 - offset]);
    }
  }

  std::cout << seed.substr(password_start, password_length) << '\n';
}
