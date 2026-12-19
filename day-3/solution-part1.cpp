#include "../shared/Constants.hpp"
#include "../shared/PairHash.hpp"
#include "../shared/ScopedTimer.hpp"
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

using Position = std::pair<std::size_t, std::size_t>;

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::vector<Position> corner_vector;
  std::unordered_set<Position, SizePairHash> corner_set;

  std::size_t num_rows = 0;
  std::string line;
  while (std::getline(file_stream, line)) {
    for (std::size_t col = 0; col < line.size(); col++) {
      if (line[col] == '#') {
        const Position point = {num_rows, col};
        corner_vector.push_back(point);
        corner_set.insert(point);
      }
    }
    num_rows++;
  }

  int count = 0;
  for (std::size_t i = 0; i < corner_vector.size(); i++) {
    const auto [row1, col1] = corner_vector[i];
    for (std::size_t j = i + 1; j < corner_vector.size(); j++) {
      const auto [row2, col2] = corner_vector[j];
      if (row1 != row2) {
        break;
      }
      const std::size_t d_col = col2 - col1;
      const std::size_t bottom_row = row1 + d_col;
      if (bottom_row >= num_rows) {
        break;
      }
      if (corner_set.contains({bottom_row, col1}) &&
          corner_set.contains({bottom_row, col2})) {
        count++;
      }
    }
  }

  std::cout << count << '\n';
}
