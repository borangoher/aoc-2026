#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

void parse_input_char(int r, int c, char input,
                      std::vector<std::vector<char>> &h_edges,
                      std::vector<std::vector<char>> &v_edges) {
  int vr = r + 1;
  int hc = c + 1;
  if (input == '#') {
    h_edges[r][hc - 1] = 'B';
    h_edges[r][hc] = 'B';
    v_edges[vr - 1][c] = 'B';
    v_edges[vr][c] = 'B';
  } else if (input == 'F') {
    h_edges[r][hc - 1] = 'B';
    h_edges[r][hc] = 'C';
    v_edges[vr - 1][c] = 'B';
    v_edges[vr][c] = 'C';
  } else if (input == '7') {
    h_edges[r][hc - 1] = 'C';
    h_edges[r][hc] = 'B';
    v_edges[vr - 1][c] = 'B';
    v_edges[vr][c] = 'C';
  } else if (input == 'L') {
    h_edges[r][hc - 1] = 'B';
    h_edges[r][hc] = 'C';
    v_edges[vr - 1][c] = 'C';
    v_edges[vr][c] = 'B';
  } else if (input == 'J') {
    h_edges[r][hc - 1] = 'C';
    h_edges[r][hc] = 'B';
    v_edges[vr - 1][c] = 'C';
    v_edges[vr][c] = 'B';
  } else if (input == '|') {
    h_edges[r][hc - 1] = 'B';
    h_edges[r][hc] = 'B';
    v_edges[vr - 1][c] = 'C';
    v_edges[vr][c] = 'C';
  } else if (input == '-') {
    h_edges[r][hc - 1] = 'C';
    h_edges[r][hc] = 'C';
    v_edges[vr - 1][c] = 'B';
    v_edges[vr][c] = 'B';
  }
}

void parse_output_char(int r, int c,
                       std::vector<std::vector<char>> &output_matrix,
                       const std::vector<std::vector<char>> &h_edges,
                       const std::vector<std::vector<char>> &v_edges) {
  int vr = r + 1;
  int hc = c + 1;
  std::string code = "";
  code.push_back(h_edges[r][hc - 1]);
  code.push_back(h_edges[r][hc]);
  code.push_back(v_edges[vr - 1][c]);
  code.push_back(v_edges[vr][c]);

  if (code == "BBBB") {
    output_matrix[r][c] = '#';
  } else if (code == "BCBC") {
    output_matrix[r][c] = 'F';
  } else if (code == "CBBC") {
    output_matrix[r][c] = '7';
  } else if (code == "BCCB") {
    output_matrix[r][c] = 'L';
  } else if (code == "CBCB") {
    output_matrix[r][c] = 'J';
  } else if (code == "BBCC") {
    output_matrix[r][c] = '|';
  } else if (code == "CCBB") {
    output_matrix[r][c] = '-';
  }
}

std::pair<int, int> count_edges(int r, int c,
                                const std::vector<std::vector<char>> &h_edges,
                                const std::vector<std::vector<char>> &v_edges) {
  int vr = r + 1;
  int hc = c + 1;
  char left = h_edges[r][hc - 1];
  char right = h_edges[r][hc];
  char up = v_edges[vr - 1][c];
  char down = v_edges[vr][c];
  std::vector<char> edges = {left, right, up, down};

  int count_blocked = 0;
  int count_connected = 0;
  for (const auto &edge : edges) {
    if (edge == 'B') {
      count_blocked++;
    } else if (edge == 'C') {
      count_connected++;
    }
  }

  return {count_connected, count_blocked};
}

void set_edges(int r, int c, std::vector<std::vector<char>> &h_edges,
               std::vector<std::vector<char>> &v_edges,
               std::vector<std::vector<std::pair<int, int>>> &edge_counts,
               bool is_connection) {
  int vr = r + 1;
  int hc = c + 1;
  if (h_edges[r][hc - 1] == 'U') {
    h_edges[r][hc - 1] = is_connection ? 'C' : 'B';
    is_connection ? edge_counts[r][c - 1].first++
                  : edge_counts[r][c - 1].second++;
    is_connection ? edge_counts[r][c].first++ : edge_counts[r][c].second++;
  }
  if (h_edges[r][hc] == 'U') {
    h_edges[r][hc] = is_connection ? 'C' : 'B';
    is_connection ? edge_counts[r][c + 1].first++
                  : edge_counts[r][c + 1].second++;
    is_connection ? edge_counts[r][c].first++ : edge_counts[r][c].second++;
  }
  if (v_edges[vr - 1][c] == 'U') {
    v_edges[vr - 1][c] = is_connection ? 'C' : 'B';
    is_connection ? edge_counts[r - 1][c].first++
                  : edge_counts[r - 1][c].second++;
    is_connection ? edge_counts[r][c].first++ : edge_counts[r][c].second++;
  }
  if (v_edges[vr][c] == 'U') {
    v_edges[vr][c] = is_connection ? 'C' : 'B';
    is_connection ? edge_counts[r + 1][c].first++
                  : edge_counts[r + 1][c].second++;
    is_connection ? edge_counts[r][c].first++ : edge_counts[r][c].second++;
  }
}

void check_counts(
    int r, int c, int size,
    const std::vector<std::vector<std::pair<int, int>>> &edge_counts,
    std::queue<std::pair<int, int>> &eval_queue) {
  if (r == -1 or r == size or c == -1 or c == size)
    return;
  if ((edge_counts[r][c].first == 2) != (edge_counts[r][c].second == 2)) {
    eval_queue.push({r, c});
  }
}

template <typename T> void print_matrix(std::vector<std::vector<T>> &matrix) {
  std::cout << std::endl;
  for (const auto &row : matrix) {
    for (const auto &elem : row) {
      std::cout << elem << " ";
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
}

void add_neighbors(int r, int c, int size,
                   std::queue<std::pair<int, int>> &neighbors,
                   std::vector<std::vector<bool>> &neighbor_added) {
  if (r != 0 and !neighbor_added[r - 1][c]) {
    neighbors.push({r - 1, c});
    neighbor_added[r - 1][c] = true;
  }
  if (r != size - 1 and !neighbor_added[r + 1][c]) {
    neighbors.push({r + 1, c});
    neighbor_added[r + 1][c] = true;
  }
  if (c != 0 and !neighbor_added[r][c - 1]) {
    neighbors.push({r, c - 1});
    neighbor_added[r][c - 1] = true;
  }
  if (c != size - 1 and !neighbor_added[r][c + 1]) {
    neighbors.push({r, c + 1});
    neighbor_added[r][c + 1] = true;
  }
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::TEST_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::string line;
  std::vector<std::vector<char>> input_matrix;
  while (std::getline(file_stream, line)) {
    std::vector<char> row(line.begin(), line.end());
    input_matrix.push_back(row);
  }

  // print_matrix(input_matrix);

  int size = input_matrix.size();
  std::vector<std::vector<char>> h_edges(size,
                                         std::vector<char>(size + 1, 'U'));
  std::vector<std::vector<char>> v_edges(size + 1,
                                         std::vector<char>(size, 'U'));
  for (int i = 0; i < size; i++) {
    h_edges[i][0] = 'B';
    h_edges[i][size] = 'B';
    v_edges[0][i] = 'B';
    v_edges[size][i] = 'B';
  }

  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size; c++) {
      parse_input_char(r, c, input_matrix[r][c], h_edges, v_edges);
    }
  }

  // print_matrix(h_edges);
  // print_matrix(v_edges);

  std::vector<std::vector<std::pair<int, int>>> edge_counts(
      size, std::vector<std::pair<int, int>>(size, {0, 0}));
  std::queue<std::pair<int, int>> eval_queue;
  std::queue<std::pair<int, int>> neighbors;
  std::vector<std::vector<bool>> neighbor_added(size,
                                                std::vector<bool>(size, false));
  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size; c++) {
      edge_counts[r][c] = count_edges(r, c, h_edges, v_edges);
      check_counts(r, c, size, edge_counts, eval_queue);
    }
  }

  while (!eval_queue.empty()) {
    int steps = eval_queue.size();
    for (int i = 0; i < steps; i++) {
      auto [r, c] = eval_queue.front();
      eval_queue.pop();

      if (edge_counts[r][c].first == 2) {
        if (edge_counts[r][c].second != 2) {
          set_edges(r, c, h_edges, v_edges, edge_counts, false);
        }
      } else {
        set_edges(r, c, h_edges, v_edges, edge_counts, true);
      }

      add_neighbors(r, c, size, neighbors, neighbor_added);
    }

    while (!neighbors.empty()) {
      auto [r, c] = neighbors.front();
      neighbors.pop();
      check_counts(r, c, size, edge_counts, eval_queue);
    }
  }

  // print_matrix(h_edges);
  // print_matrix(v_edges);

  std::vector<std::vector<char>> output_matrix(size,
                                               std::vector<char>(size, '.'));
  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size; c++) {
      parse_output_char(r, c, output_matrix, h_edges, v_edges);
    }
  }

  print_matrix(output_matrix);

  std::unordered_map<char, int> print_time_map = {
      {'#', 0}, {'.', 0}, {'|', 2},  {'-', 3},
      {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13},
  };

  long total_time = 0;
  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size; c++) {
      int pos_mult = 1 + r + c * 1000;
      int char_time = print_time_map[output_matrix[r][c]];
      total_time += pos_mult * char_time;
    }
  }

  std::cout << total_time << std::endl;

  return 0;
}
