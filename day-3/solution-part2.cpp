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
      const std::size_t d_row = row2 - row1;
      if (d_row > col1) {
        break;
      }
      if (col2 <= col1) {
        continue;
      }
      const std::size_t d_col = col2 - col1;
      if (row2 + d_col >= num_rows) {
        continue;
      }
      if (corner_set.contains({row1 + d_col, col1 - d_row}) &&
          corner_set.contains({row2 + d_col, col2 - d_row})) {
        count++;
      }
    }
  }

  std::cout << count << '\n';
}
