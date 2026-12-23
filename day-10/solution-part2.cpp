#include "../shared/Constants.hpp"
#include "../shared/PairHash.hpp"
#include "../shared/ScopedTimer.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using Region = std::vector<std::string>;
using Cell = std::pair<std::size_t, std::size_t>;
using Positions = std::vector<Cell>;
using DistanceGrid = std::vector<std::vector<std::size_t>>;

struct Piece {
  std::vector<std::array<std::uint32_t, 4>> moves;
  std::vector<std::size_t> distance;
  std::uint32_t start = 0;
  std::uint32_t goal = 0;
  unsigned bits = 0;
  unsigned shift = 0;
  std::uint64_t mask = 0;
};

struct StateHash {
  std::size_t operator()(std::uint64_t state) const noexcept {
    return split_mix_64(state);
  }
};

using DistanceMap = std::unordered_map<std::uint64_t, std::size_t, StateHash>;

struct SearchState {
  std::size_t estimate;
  std::size_t distance;
  std::uint64_t state;
};

struct EstimateGreater {
  bool operator()(const SearchState &lhs, const SearchState &rhs) const {
    return lhs.estimate > rhs.estimate;
  }
};

using SearchHeap =
    std::priority_queue<SearchState, std::vector<SearchState>, EstimateGreater>;

constexpr std::size_t unreached = std::numeric_limits<std::size_t>::max();
constexpr std::uint32_t unnumbered = std::numeric_limits<std::uint32_t>::max();

std::array<Cell, 4> neighbors_of(const Cell &cell) {
  const auto [row, col] = cell;
  return {{{row - 1, col}, {row + 1, col}, {row, col - 1}, {row, col + 1}}};
}

DistanceGrid shelter_distances(const Region &region) {
  DistanceGrid distance(region.size(),
                        std::vector<std::size_t>(region[0].size(), unreached));

  std::queue<Cell> cells;
  for (std::size_t row = 0; row < region.size(); row++) {
    for (std::size_t col = 0; col < region[row].size(); col++) {
      if (region[row][col] == 'S') {
        distance[row][col] = 0;
        cells.push({row, col});
      }
    }
  }

  while (!cells.empty()) {
    const auto [row, col] = cells.front();
    cells.pop();
    for (const auto &[next_row, next_col] : neighbors_of({row, col})) {
      if (region[next_row][next_col] != '#' &&
          distance[next_row][next_col] == unreached) {
        distance[next_row][next_col] = distance[row][col] + 1;
        cells.push({next_row, next_col});
      }
    }
  }

  return distance;
}

Positions get_positions(const Region &region, char target) {
  Positions result;

  for (std::size_t row = 0; row < region.size(); row++) {
    for (std::size_t col = 0; col < region[row].size(); col++) {
      if (region[row][col] == target) {
        result.push_back({row, col});
      }
    }
  }

  return result;
}

Piece build_piece(const Region &region, const Cell &start, const Cell &goal,
                  const DistanceGrid &shelter_distance) {
  std::vector<std::vector<std::uint32_t>> local_index(
      region.size(), std::vector<std::uint32_t>(region[0].size(), unnumbered));
  std::vector<Cell> cells = {start};
  local_index[start.first][start.second] = 0;
  for (std::size_t i = 0; i < cells.size(); i++) {
    for (const auto &[row, col] : neighbors_of(cells[i])) {
      if (region[row][col] != '#' && local_index[row][col] == unnumbered) {
        local_index[row][col] = static_cast<std::uint32_t>(cells.size());
        cells.push_back({row, col});
      }
    }
  }

  Piece piece;
  piece.moves.resize(cells.size());
  piece.distance.resize(cells.size());
  for (std::size_t i = 0; i < cells.size(); i++) {
    const auto [row, col] = cells[i];
    piece.distance[i] = shelter_distance[row][col];
    const auto neighbors = neighbors_of(cells[i]);
    for (std::size_t direction = 0; direction < neighbors.size(); direction++) {
      const auto [next_row, next_col] = neighbors[direction];
      piece.moves[i][direction] = region[next_row][next_col] == '#'
                                      ? static_cast<std::uint32_t>(i)
                                      : local_index[next_row][next_col];
    }
  }

  piece.start = 0;
  piece.goal = local_index[goal.first][goal.second];
  piece.bits = static_cast<unsigned>(std::bit_width(cells.size() - 1));
  piece.mask = (std::uint64_t{1} << piece.bits) - 1;
  return piece;
}

std::vector<Piece> build_pieces(const Region &region) {
  const Positions starts = get_positions(region, '@');
  const Positions goals = get_positions(region, 'S');
  const DistanceGrid shelter_distance = shelter_distances(region);

  std::vector<Piece> pieces;
  unsigned shift = 0;
  for (std::size_t i = 0; i < starts.size(); i++) {
    Piece piece = build_piece(region, starts[i], goals[i], shelter_distance);
    piece.shift = shift;
    shift += piece.bits;
    pieces.push_back(std::move(piece));
  }

  return pieces;
}

unsigned state_bits(const std::vector<Piece> &pieces) {
  return pieces.empty() ? 0 : pieces.back().shift + pieces.back().bits;
}

std::uint32_t cell_of(std::uint64_t state, const Piece &piece) {
  return static_cast<std::uint32_t>((state >> piece.shift) & piece.mask);
}

std::uint64_t apply_move(std::uint64_t state, std::size_t direction,
                         const std::vector<Piece> &pieces) {
  std::uint64_t next = 0;
  for (const Piece &piece : pieces) {
    const std::uint32_t cell = cell_of(state, piece);
    next |= std::uint64_t{piece.moves[cell][direction]} << piece.shift;
  }
  return next;
}

std::size_t heuristic(std::uint64_t state, const std::vector<Piece> &pieces) {
  return std::accumulate(pieces.begin(), pieces.end(), std::size_t{0},
                         [state](std::size_t largest, const Piece &piece) {
                           return std::max(
                               largest, piece.distance[cell_of(state, piece)]);
                         });
}

std::size_t a_star_multi(const std::vector<Piece> &pieces) {
  std::uint64_t start_state = 0;
  std::uint64_t goal_state = 0;
  for (const Piece &piece : pieces) {
    start_state |= std::uint64_t{piece.start} << piece.shift;
    goal_state |= std::uint64_t{piece.goal} << piece.shift;
  }

  DistanceMap best_distances;
  SearchHeap search_heap;
  best_distances.emplace(start_state, 0);
  search_heap.push({heuristic(start_state, pieces), 0, start_state});

  while (!search_heap.empty()) {
    const SearchState current = search_heap.top();
    search_heap.pop();
    if (current.distance > best_distances.at(current.state)) {
      continue;
    }

    if (current.state == goal_state) {
      return current.distance;
    }

    const std::size_t next_distance = current.distance + 1;
    for (std::size_t direction = 0; direction < 4; direction++) {
      const std::uint64_t next_state =
          apply_move(current.state, direction, pieces);
      const auto [entry, inserted] =
          best_distances.try_emplace(next_state, next_distance);
      if (!inserted && entry->second <= next_distance) {
        continue;
      }
      entry->second = next_distance;
      search_heap.push({next_distance + heuristic(next_state, pieces),
                        next_distance, next_state});
    }
  }

  return unreached;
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

  std::vector<std::vector<Piece>> region_pieces;
  for (const auto &current_region : regions) {
    std::vector<Piece> pieces = build_pieces(current_region);
    if (state_bits(pieces) > 64) {
      std::cerr << "A region does not fit in a 64-bit state.\n";
      return 1;
    }
    region_pieces.push_back(std::move(pieces));
  }

  const std::size_t result = std::accumulate(
      region_pieces.begin(), region_pieces.end(), std::size_t{1},
      [](std::size_t product, const std::vector<Piece> &pieces) {
        return product * a_star_multi(pieces);
      });

  std::cout << result << '\n';
}
