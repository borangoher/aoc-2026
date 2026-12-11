#include "../shared/Printer.hpp"
#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <climits>
#include <cstddef>
#include <fstream>
#include <functional>
#include <iostream>
#include <queue>
#include <span>
#include <string>
#include <unordered_map>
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

using SparseNDMap = std::unordered_map<std::vector<size_t>, int, VectorHash>;

using IndexCollection = std::vector<std::pair<int, int>>;
using ScoredIndexCollection = std::pair<int, IndexCollection>;

struct {
  bool operator()(const ScoredIndexCollection &l,
                  const ScoredIndexCollection &r) const {
    return l.first > r.first;
  }
} scoreGreater;

using IndexHeap = std::priority_queue<ScoredIndexCollection,
                                      std::vector<ScoredIndexCollection>,
                                      decltype(scoreGreater)>;

std::vector<size_t> flatten(const IndexCollection &pairs) {
  std::vector<size_t> result;
  result.reserve(pairs.size() * 2);

  for (const auto &[first, second] : pairs) {
    result.push_back(first);
    result.push_back(second);
  }

  return result;
}

IndexCollection get_indices(const std::vector<std::vector<char>> &region,
                            char target) {
  int r_size = region.size();
  int c_size = region[0].size();
  IndexCollection result;

  for (int r = 0; r < r_size; r++) {
    for (int c = 0; c < c_size; c++) {
      if (region[r][c] == target) {
        result.push_back({r, c});
      }
    }
  }

  return result;
}

int get_norm1_dist(const IndexCollection &indices,
                   const IndexCollection &goals) {
  int max_dist = 0;

  for (int i = 0; i < indices.size(); i++) {
    auto [r, c] = indices[i];
    auto [gr, gc] = goals[i];

    int dr = std::abs(r - gr);
    int dc = std::abs(c - gc);

    max_dist = std::max(max_dist, dr + dc);
  }

  return max_dist;
}

void check_direction(const IndexCollection &indices,
                     const IndexCollection &end_indices,
                     std::pair<int, int> direction, SparseNDMap &score_map,
                     IndexHeap &score_heap,
                     const std::vector<std::vector<char>> &region) {
  IndexCollection new_indices;

  for (int i = 0; i < indices.size(); i++) {
    const auto [r, c] = indices[i];
    int mr = r + direction.first;
    int mc = c + direction.second;
    bool can_move = region[mr][mc] != '#';
    if (can_move) {
      new_indices.push_back({mr, mc});
    } else {
      new_indices.push_back({r, c});
    }
  }

  int new_score = score_map[flatten(indices)] + 1;
  std::vector<size_t> flat = flatten(new_indices);
  int map_val = score_map.contains(flat) ? score_map[flat] : INT_MAX;
  if (new_score < map_val) {
    score_map[flat] = new_score;
    score_heap.push(
        {new_score + get_norm1_dist(new_indices, end_indices), new_indices});
  }
}

void add_neighbors(const IndexCollection &indices,
                   const IndexCollection &end_indices, SparseNDMap &score_map,
                   IndexHeap &score_heap,
                   const std::vector<std::vector<char>> &region) {

  check_direction(indices, end_indices, {-1, 0}, score_map, score_heap, region);
  check_direction(indices, end_indices, {+1, 0}, score_map, score_heap, region);
  check_direction(indices, end_indices, {0, -1}, score_map, score_heap, region);
  check_direction(indices, end_indices, {0, +1}, score_map, score_heap, region);
}

int a_star_multi(const std::vector<std::vector<char>> &region) {
  IndexCollection start_indices = get_indices(region, '@');
  IndexCollection end_indices = get_indices(region, 'S');

  SparseNDMap score_map;
  IndexHeap score_heap;

  score_heap.push({get_norm1_dist(start_indices, end_indices), start_indices});
  std::vector<size_t> flat = flatten(start_indices);
  score_map.insert({flat, 0});

  while (!score_heap.empty()) {
    auto [score, indices] = score_heap.top();
    score_heap.pop();
    if (score >
        score_map[flatten(indices)] + get_norm1_dist(indices, end_indices)) {
      continue;
    }

    bool all_sheltered = true;
    for (int i = 0; i < indices.size(); i++) {
      all_sheltered = all_sheltered and
                      (indices[i].first == end_indices[i].first) and
                      (indices[i].second == end_indices[i].second);
    }
    if (all_sheltered) {
      return score_map[flatten(end_indices)];
    }

    add_neighbors(indices, end_indices, score_map, score_heap, region);
  }

  return -1;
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
    int steps = a_star_multi(mat);
    std::cout << "Steps: " << steps << "." << std::endl;
    result *= steps;
  }

  std::cout << "Result: " << result << "." << std::endl;

  return 0;
}
