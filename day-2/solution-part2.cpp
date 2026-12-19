#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string_view>

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  constexpr std::size_t num_colors = 6;
  constexpr std::string_view colors = "roygbv";
  constexpr std::array<int, num_colors> color_distances = {6, 1, 2, 3, 4, 5};
  std::array<int, num_colors> color_counts{};

  char current_char = '\0';
  while (file_stream >> current_char) {
    const std::size_t current_color = colors.find(current_char);
    color_counts[current_color]++;
  }

  int distance = 0;
  int nearest_position = num_colors;
  for (std::size_t i = 0; i < num_colors; i++) {
    distance += color_counts[i] * static_cast<int>(num_colors);
    if (color_counts[i] != 0) {
      nearest_position = std::min(nearest_position, color_distances[i]);
    }
  }
  distance -= static_cast<int>(num_colors) - nearest_position;

  std::cout << distance << '\n';
}
