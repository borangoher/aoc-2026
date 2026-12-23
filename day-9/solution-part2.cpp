#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <numeric>
#include <queue>
#include <string>
#include <utility>
#include <vector>

enum class Edge : char { Unknown, Blocked, Connected };

struct Shape {
  char symbol;
  std::array<Edge, 4> edges; // left, right, up, down
  std::size_t weight;
};

constexpr Edge B = Edge::Blocked;
constexpr Edge C = Edge::Connected;
constexpr std::array<Shape, 7> shapes = {{
    {'#', {B, B, B, B}, 0},
    {'|', {B, B, C, C}, 2},
    {'-', {C, C, B, B}, 3},
    {'F', {B, C, B, C}, 5},
    {'7', {C, B, B, C}, 7},
    {'L', {B, C, C, B}, 11},
    {'J', {C, B, C, B}, 13},
}};

struct Board {
  std::size_t size = 0;
  std::vector<std::vector<Edge>> horizontal;
  std::vector<std::vector<Edge>> vertical;

  std::array<Edge *, 4> edges_of(std::size_t row, std::size_t col) {
    return {&horizontal[row][col], &horizontal[row][col + 1],
            &vertical[row][col], &vertical[row + 1][col]};
  }

  std::array<Edge, 4> edge_states(std::size_t row, std::size_t col) const {
    return {horizontal[row][col], horizontal[row][col + 1], vertical[row][col],
            vertical[row + 1][col]};
  }

  std::size_t index(std::size_t row, std::size_t col) const {
    return row * size + col;
  }
};

struct EdgeCounts {
  std::size_t connected = 0;
  std::size_t blocked = 0;
};

using Cell = std::pair<std::size_t, std::size_t>;

Board read_board(const std::vector<std::string> &lines) {
  Board board;
  board.size = lines.size();
  board.horizontal.assign(board.size,
                          std::vector<Edge>(board.size + 1, Edge::Unknown));
  board.vertical.assign(board.size + 1,
                        std::vector<Edge>(board.size, Edge::Unknown));
  for (std::size_t i = 0; i < board.size; i++) {
    board.horizontal[i][0] = B;
    board.horizontal[i][board.size] = B;
    board.vertical[0][i] = B;
    board.vertical[board.size][i] = B;
  }

  for (std::size_t row = 0; row < board.size; row++) {
    for (std::size_t col = 0; col < board.size; col++) {
      const auto shape =
          std::ranges::find(shapes, lines[row][col], &Shape::symbol);
      if (shape == shapes.end()) {
        continue;
      }
      const auto edges = board.edges_of(row, col);
      for (std::size_t i = 0; i < edges.size(); i++) {
        *edges[i] = shape->edges[i];
      }
    }
  }
  return board;
}

EdgeCounts count_edges(const Board &board, std::size_t row, std::size_t col) {
  EdgeCounts counts;
  for (const Edge edge : board.edge_states(row, col)) {
    if (edge == C) {
      counts.connected++;
    } else if (edge == B) {
      counts.blocked++;
    }
  }
  return counts;
}

struct DisjointSets {
  std::vector<std::size_t> parent;
  std::vector<std::size_t> rank;

  explicit DisjointSets(std::size_t count) : parent(count), rank(count, 0) {
    std::iota(parent.begin(), parent.end(), std::size_t{0});
  }

  std::size_t find(std::size_t element) {
    if (parent[element] != element) {
      parent[element] = find(parent[element]);
    }
    return parent[element];
  }

  void unite(std::size_t element_1, std::size_t element_2) {
    const std::size_t root_1 = find(element_1);
    const std::size_t root_2 = find(element_2);
    if (root_1 == root_2) {
      return;
    }
    if (rank[root_1] < rank[root_2]) {
      parent[root_1] = root_2;
    } else if (rank[root_1] > rank[root_2]) {
      parent[root_2] = root_1;
    } else {
      parent[root_2] = root_1;
      rank[root_1]++;
    }
  }
};

DisjointSets group_connected(const Board &board) {
  DisjointSets groups(board.size * board.size);
  for (std::size_t row = 0; row < board.size; row++) {
    for (std::size_t col = 0; col < board.size; col++) {
      if (board.vertical[row + 1][col] == C) {
        groups.unite(board.index(row, col), board.index(row + 1, col));
      }
      if (board.horizontal[row][col + 1] == C) {
        groups.unite(board.index(row, col), board.index(row, col + 1));
      }
    }
  }
  return groups;
}

std::array<Cell, 4> neighbors_of(std::size_t row, std::size_t col) {
  return {{{row, col - 1}, {row, col + 1}, {row - 1, col}, {row + 1, col}}};
}

void propagate(Board &board, DisjointSets &groups, std::queue<Cell> &cells) {
  while (!cells.empty()) {
    const auto [row, col] = cells.front();
    cells.pop();

    const EdgeCounts counts = count_edges(board, row, col);
    if (counts.connected != 2 && counts.blocked != 2) {
      continue;
    }

    const Edge fill = counts.connected == 2 ? B : C;
    const auto edges = board.edges_of(row, col);
    const auto neighbors = neighbors_of(row, col);
    for (std::size_t i = 0; i < edges.size(); i++) {
      if (*edges[i] == Edge::Unknown) {
        *edges[i] = fill;
        const auto [next_row, next_col] = neighbors[i];
        if (fill == C) {
          groups.unite(board.index(row, col), board.index(next_row, next_col));
        }
        cells.push(neighbors[i]);
      }
    }
  }
}

bool block_closing_edges(Board &board, DisjointSets &groups,
                         std::queue<Cell> &cells) {
  const std::size_t size = board.size;
  bool blocked_any = false;
  for (std::size_t row = 0; row < size; row++) {
    for (std::size_t col = 0; col < size; col++) {
      if (count_edges(board, row, col).connected == 2) {
        continue;
      }
      Edge &down = board.vertical[row + 1][col];
      if (down == Edge::Unknown &&
          groups.find(board.index(row, col)) ==
              groups.find(board.index(row + 1, col))) {
        down = B;
        cells.push({row, col});
        cells.push({row + 1, col});
        blocked_any = true;
      }
      Edge &right = board.horizontal[row][col + 1];
      if (right == Edge::Unknown &&
          groups.find(board.index(row, col)) ==
              groups.find(board.index(row, col + 1))) {
        right = B;
        cells.push({row, col});
        cells.push({row, col + 1});
        blocked_any = true;
      }
    }
  }
  return blocked_any;
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(file_stream, line)) {
    lines.push_back(line);
  }

  Board board = read_board(lines);
  const std::size_t size = board.size;

  std::queue<Cell> cells;
  for (std::size_t row = 0; row < size; row++) {
    for (std::size_t col = 0; col < size; col++) {
      cells.push({row, col});
    }
  }
  DisjointSets groups = group_connected(board);
  propagate(board, groups, cells);
  while (block_closing_edges(board, groups, cells)) {
    propagate(board, groups, cells);
  }

  std::size_t total_time = 0;
  for (std::size_t row = 0; row < size; row++) {
    for (std::size_t col = 0; col < size; col++) {
      const auto shape =
          std::ranges::find(shapes, board.edge_states(row, col), &Shape::edges);
      if (shape != shapes.end()) {
        total_time += (1 + row + col * 1000) * shape->weight;
      }
    }
  }

  std::cout << total_time << '\n';
}
