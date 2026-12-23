#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using Region = std::vector<std::string>;
using Cell = std::pair<std::size_t, std::size_t>;

constexpr std::size_t unreached = std::numeric_limits<std::size_t>::max();

std::size_t total_shelter_distance(const Region &region) {
  const std::size_t rows = region.size();
  const std::size_t cols = region[0].size();
  std::vector<std::vector<std::size_t>> distance(
      rows, std::vector<std::size_t>(cols, unreached));

  std::queue<Cell> cells;
  for (std::size_t row = 0; row < rows; row++) {
    for (std::size_t col = 0; col < cols; col++) {
      if (region[row][col] == 'S') {
        distance[row][col] = 0;
        cells.push({row, col});
      }
    }
  }

  while (!cells.empty()) {
    const auto [row, col] = cells.front();
    cells.pop();
    const std::array<Cell, 4> neighbors = {
        {{row - 1, col}, {row + 1, col}, {row, col - 1}, {row, col + 1}}};
    for (const auto &[next_row, next_col] : neighbors) {
      if (region[next_row][next_col] != '#' &&
          distance[next_row][next_col] == unreached) {
        distance[next_row][next_col] = distance[row][col] + 1;
        cells.push({next_row, next_col});
      }
    }
  }

  std::size_t total = 0;
  for (std::size_t row = 0; row < rows; row++) {
    for (std::size_t col = 0; col < cols; col++) {
      if (region[row][col] == '@') {
        total += distance[row][col];
      }
    }
  }
  return total;
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::vector<Region> regions;
  Region region;
  std::string line;
  while (std::getline(file_stream, line)) {
    if (line.empty()) {
      regions.push_back(region);
      region.clear();
    } else {
      region.push_back(line);
    }
  }
  regions.push_back(region);

  const std::size_t result =
      std::accumulate(regions.begin(), regions.end(), std::size_t{1},
                      [](std::size_t product, const Region &current_region) {
                        return product * total_shelter_distance(current_region);
                      });

  std::cout << result << '\n';
}
