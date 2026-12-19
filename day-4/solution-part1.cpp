#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>

bool fits_pattern(const std::string &line, std::size_t len) {
  for (std::size_t start = 0; start < len; start++) {
    char color = '?';
    for (std::size_t i = start; i < line.size(); i += len) {
      if (line[i] == '?' || line[i] == color) {
        continue;
      }
      if (color != '?') {
        return false;
      }
      color = line[i];
    }
  }
  return true;
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::size_t total = 0;
  std::string line;
  while (std::getline(file_stream, line)) {
    std::size_t len = 1;
    while (!fits_pattern(line, len)) {
      len++;
    }
    total += len;
  }

  std::cout << total << '\n';
}
