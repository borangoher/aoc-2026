#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string_view>

constexpr std::string_view colors = "roygbv";

constexpr std::array<std::array<int, 6>, 6> color_distances = {{
    {6, 1, 2, 3, 4, 5},
    {5, 6, 1, 2, 3, 4},
    {4, 5, 6, 1, 2, 3},
    {3, 4, 5, 6, 1, 2},
    {2, 3, 4, 5, 6, 1},
    {1, 2, 3, 4, 5, 6},
}};

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  int distance = 0;
  std::size_t last_color = colors.find('r');
  char current_char = '\0';
  while (file_stream >> current_char) {
    const std::size_t current_color = colors.find(current_char);
    distance += color_distances[last_color][current_color];
    last_color = current_color;
  }

  std::cout << distance << '\n';
}
