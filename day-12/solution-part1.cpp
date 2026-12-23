#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

enum Side : std::size_t { North, East, South, West };
constexpr std::array<Side, 4> sides = {North, East, South, West};

using Cell = std::pair<std::size_t, std::size_t>;
using SideCosts = std::array<std::array<std::size_t, 4>, 4>;
using CostTable = std::unordered_map<char, SideCosts>;

constexpr std::size_t unreachable = std::numeric_limits<std::size_t>::max();

struct Room {
  std::vector<std::string> layout;
  std::vector<std::string> maze;
};

struct SearchState {
  std::size_t cost = 0;
  Cell cell;
  Side entry = North;
};

struct CostGreater {
  bool operator()(const SearchState &lhs, const SearchState &rhs) const {
    return lhs.cost > rhs.cost;
  }
};

using SearchHeap =
    std::priority_queue<SearchState, std::vector<SearchState>, CostGreater>;

Side opposite(Side side) { return static_cast<Side>((side + 2) % 4); }

Cell midpoint(Side side, std::size_t size) {
  const std::size_t mid = size / 2;
  switch (side) {
  case North:
    return {0, mid};
  case East:
    return {mid, size - 1};
  case South:
    return {size - 1, mid};
  case West:
    return {mid, 0};
  }
  return {mid, mid};
}

std::optional<Cell> step(const Cell &cell, Side side, std::size_t size) {
  const auto [row, col] = cell;
  switch (side) {
  case North:
    return row == 0 ? std::nullopt : std::optional<Cell>{{row - 1, col}};
  case East:
    return col == size - 1 ? std::nullopt : std::optional<Cell>{{row, col + 1}};
  case South:
    return row == size - 1 ? std::nullopt : std::optional<Cell>{{row + 1, col}};
  case West:
    return col == 0 ? std::nullopt : std::optional<Cell>{{row, col - 1}};
  }
  return std::nullopt;
}

SideCosts unreachable_costs() {
  SideCosts costs;
  for (auto &row : costs) {
    row.fill(unreachable);
  }
  return costs;
}

std::vector<std::string> read_block(std::istream &stream) {
  std::vector<std::string> lines;
  std::string line;
  while (std::getline(stream, line) && !line.empty()) {
    lines.push_back(line);
  }
  return lines;
}

SideCosts mundane_costs(const std::vector<std::string> &maze) {
  const std::size_t size = maze.size();
  SideCosts costs = unreachable_costs();

  for (const Side start : sides) {
    std::vector<std::vector<std::size_t>> distance(
        size, std::vector<std::size_t>(size, unreachable));
    const Cell origin = midpoint(start, size);
    distance[origin.first][origin.second] = 0;

    std::queue<Cell> cells;
    cells.push(origin);
    while (!cells.empty()) {
      const Cell cell = cells.front();
      cells.pop();
      for (const Side direction : sides) {
        const std::optional<Cell> next = step(cell, direction, size);
        if (!next) {
          continue;
        }
        const auto [row, col] = *next;
        if (maze[row][col] == '#' || distance[row][col] != unreachable) {
          continue;
        }
        distance[row][col] = distance[cell.first][cell.second] + 1;
        cells.push(*next);
      }
    }

    for (const Side end : sides) {
      const auto [row, col] = midpoint(end, size);
      costs[start][end] = distance[row][col];
    }
  }

  return costs;
}

SideCosts crossing_costs(const std::vector<std::string> &layout,
                         const CostTable &previous) {
  const std::size_t size = layout.size();
  const auto index = [size](const Cell &cell, Side entry) {
    return (cell.first * size + cell.second) * sides.size() + entry;
  };
  SideCosts costs = unreachable_costs();

  for (const Side start : sides) {
    std::vector<std::size_t> best(size * size * sides.size(), unreachable);
    SearchHeap search_heap;
    const Cell origin = midpoint(start, size);
    best[index(origin, start)] = 0;
    search_heap.push({0, origin, start});

    while (!search_heap.empty()) {
      const SearchState current = search_heap.top();
      search_heap.pop();
      if (current.cost > best[index(current.cell, current.entry)]) {
        continue;
      }

      const auto [row, col] = current.cell;
      const auto child = previous.find(layout[row][col]);
      if (child == previous.end()) {
        continue;
      }

      for (const Side exit : sides) {
        const std::size_t crossing = child->second[current.entry][exit];
        if (crossing == unreachable) {
          continue;
        }
        const std::size_t cost = current.cost + crossing;
        if (current.cell == midpoint(exit, size)) {
          costs[start][exit] = std::min(costs[start][exit], cost);
          continue;
        }

        const std::optional<Cell> next = step(current.cell, exit, size);
        if (!next) {
          continue;
        }
        const Side entry = opposite(exit);
        std::size_t &next_best = best[index(*next, entry)];
        if (cost + 1 < next_best) {
          next_best = cost + 1;
          search_heap.push({cost + 1, *next, entry});
        }
      }
    }
  }

  return costs;
}

int main() {
  ScopedTimer timer;
  constexpr char target_room = 'T';
  constexpr std::size_t target_depth = 9;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::unordered_map<char, Room> rooms;
  std::string line;
  while (std::getline(file_stream, line)) {
    if (line.empty()) {
      continue;
    }
    const char key = line[6];
    std::getline(file_stream, line);
    Room room;
    room.layout = read_block(file_stream);
    room.maze = read_block(file_stream);
    rooms.emplace(key, std::move(room));
  }

  CostTable costs;
  for (const auto &[key, room] : rooms) {
    costs[key] = mundane_costs(room.maze);
  }

  for (std::size_t depth = 1; depth <= target_depth; depth++) {
    CostTable next_costs;
    for (const auto &[key, room] : rooms) {
      next_costs[key] = crossing_costs(room.layout, costs);
    }
    costs = std::move(next_costs);
  }

  std::cout << costs.at(target_room)[West][East] << '\n';
}
