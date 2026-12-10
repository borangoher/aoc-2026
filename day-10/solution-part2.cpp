#include "../shared/Printer.hpp"
#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <fstream>
#include <functional>
#include <iostream>
#include <ranges>
#include <span>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

struct VectorHash {
  size_t operator()(std::span<const size_t> s) const noexcept {
    size_t seed = s.size();
    for (size_t val : s) {
      seed ^= std::hash<size_t>{}(val) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }
    return seed;
  }
};

using SparseNDSet = std::unordered_set<std::vector<size_t>, VectorHash>;

std::vector<size_t> flatten(const std::vector<std::pair<int, int>> &pairs) {
  std::vector<size_t> result;
  result.reserve(pairs.size() * 2);

  for (const auto &[first, second] : pairs) {
    result.push_back(first);
    result.push_back(second);
  }

  return result;
}

std::vector<std::pair<int, int>>
get_start_indices(const std::vector<std::vector<char>> &region) {
  int r_size = region.size();
  int c_size = region[0].size();
  std::vector<std::pair<int, int>> result;

  for (int r = 0; r < r_size; r++) {
    for (int c = 0; c < c_size; c++) {
      if (region[r][c] == '@') {
        result.push_back({r, c});
      }
    }
  }

  return result;
}

void check_direction(const std::vector<std::pair<int, int>> &indices,
                     std::pair<int, int> direction, int bound_size,
                     SparseNDSet &visited,
                     std::queue<std::vector<std::pair<int, int>>> &search_queue,
                     const std::vector<std::vector<char>> &region) {
  std::vector<std::pair<int, int>> new_indices;

  for (int i = 0; i < indices.size(); i++) {
    const auto [r, c] = indices[i];
    int mr = r + direction.first;
    int mc = c + direction.second;
    bool can_move = r != bound_size and region[mr][mc] != '#';
    if (can_move) {
      new_indices.push_back({mr, mc});
    } else {
      new_indices.push_back({r, c});
    }
  }

  std::vector<size_t> flat = flatten(new_indices);
  if (!visited.contains(flat)) {
    search_queue.push(new_indices);
    visited.insert(flat);
  }
}

void add_neighbors(const std::vector<std::pair<int, int>> &indices, int r_size,
                   int c_size, SparseNDSet &visited,
                   std::queue<std::vector<std::pair<int, int>>> &search_queue,
                   const std::vector<std::vector<char>> &region) {

  check_direction(indices, {-1, 0}, 0, visited, search_queue, region);
  check_direction(indices, {+1, 0}, r_size - 1, visited, search_queue, region);
  check_direction(indices, {0, -1}, 0, visited, search_queue, region);
  check_direction(indices, {0, +1}, c_size + 1, visited, search_queue, region);
}

int bfs_multi(const std::vector<std::vector<char>> &region) {
  int r_size = region.size();
  int c_size = region[0].size();

  std::queue<std::vector<std::pair<int, int>>> search_queue;
  std::vector<std::pair<int, int>> start_indices = get_start_indices(region);
  search_queue.push(start_indices);

  SparseNDSet visited;
  std::vector<size_t> flat = flatten(start_indices);
  visited.insert(flat);

  int step = 0;
  while (!search_queue.empty()) {
    int step_size = search_queue.size();

    for (int i = 0; i < step_size; i++) {
      auto indices = search_queue.front();
      // std::cout << std::endl;
      // for (const auto &[r, c] : indices) {
      //   std::cout << "(" << r << ", " << c << "), ";
      // }
      // std::cout << std::endl;

      bool all_sheltered = true;
      for (const auto &[r, c] : indices) {
        all_sheltered = all_sheltered and (region[r][c] == 'S');
      }
      if (all_sheltered) {
        return step;
      }

      search_queue.pop();
      add_neighbors(indices, r_size, c_size, visited, search_queue, region);
    }

    step++;
  }

  return step;
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::string line;
  std::vector<std::vector<std::vector<char>>> input_matrices;
  std::vector<std::vector<char>> matrix;
  while (std::getline(file_stream, line)) {
    if (line.empty()) {
      input_matrices.push_back(matrix);
      matrix.clear();
    } else {
      std::vector<char> row(line.begin(), line.end());
      matrix.push_back(row);
    }
  }
  input_matrices.push_back(matrix);

  long result = 1;
  for (const auto &mat : input_matrices) {
    Printer::print_matrix(mat);
    int steps = bfs_multi(mat);
    std::cout << "Steps: " << steps << "." << std::endl;
    result *= steps;
  }

  std::cout << "Result: " << result << "." << std::endl;

  return 0;
}
