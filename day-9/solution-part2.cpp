#include "../shared/Printer.hpp"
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
  if ((edge_counts[r][c].first == 2) != (edge_counts[r][c].second == 2)) {
    eval_queue.push({r, c});
  }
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

void solve_part1(int size, std::vector<std::vector<char>> &h_edges,
                 std::vector<std::vector<char>> &v_edges) {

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
    neighbor_added.assign(size, std::vector<bool>(size, false));

    while (!neighbors.empty()) {
      auto [r, c] = neighbors.front();
      neighbors.pop();
      check_counts(r, c, size, edge_counts, eval_queue);
    }
  }
}

bool check_assign_vertical(
    int r, int c, int i, std::vector<std::vector<char>> &v_edges,
    const std::vector<std::vector<char>> &h_edges,
    std::vector<std::vector<std::vector<bool>>> &v_check_map) {
  if (v_check_map[r][c][i]) {
    return false;
  }
  v_check_map[r][c][i] = true;
  std::vector<std::pair<int, int>> unresolved_edges;
  std::vector<std::pair<int, int>> blocked_edges;
  for (int j = 0; j < i; j++) {
    if (v_edges[r + j][c] == 'U') {
      unresolved_edges.push_back({r + j, c});
    }
    if (v_edges[r + j][c] == 'B') {
      blocked_edges.push_back({r + j, c});
    }
    if (v_edges[r + j][c + 1] == 'U') {
      unresolved_edges.push_back({r + j, c + 1});
    }
    if (v_edges[r + j][c + 1] == 'B') {
      blocked_edges.push_back({r + j, c + 1});
    }
  }
  if ((unresolved_edges.size() == 1) and (blocked_edges.size() == 1)) {
    auto [mr, mc] = blocked_edges[0];
    int direction = mc == c ? -1 : 1;
    int hr = mr - 1;
    int hc = mc == c ? mc : mc + 1;
    int vc = mc + direction;
    while ((vc != v_edges[0].size()) and (vc != -1)) {
      if ((h_edges[hr][hc] == h_edges[hr + 1][hc]) and
          (h_edges[hr][hc] == 'C')) {
        if (v_edges[mr][vc] == 'C') {
          blocked_edges.clear();
          break;
        }
        if (v_edges[mr][vc] == 'U') {
          break;
        }
      } else {
        break;
      }
      hc += direction;
      vc += direction;
    }
  }
  if ((unresolved_edges.size() == 1) and (blocked_edges.size() == 0)) {
    auto [mr, mc] = unresolved_edges[0];
    v_edges[mr][mc] = 'B';
    return true;
  }
  return false;
}

bool check_assign_horizontal(
    int r, int c, int i, std::vector<std::vector<char>> &h_edges,
    const std::vector<std::vector<char>> &v_edges,
    std::vector<std::vector<std::vector<bool>>> &h_check_map) {
  if (h_check_map[r][c][i]) {
    return false;
  }
  h_check_map[r][c][i] = true;
  std::vector<std::pair<int, int>> unresolved_edges;
  std::vector<std::pair<int, int>> blocked_edges;
  for (int j = 0; j < i; j++) {
    if (h_edges[r][c + j] == 'U') {
      unresolved_edges.push_back({r, c + j});
    }
    if (h_edges[r][c + j] == 'B') {
      blocked_edges.push_back({r, c + j});
    }
    if (h_edges[r + 1][c + j] == 'U') {
      unresolved_edges.push_back({r + 1, c + j});
    }
    if (h_edges[r + 1][c + j] == 'B') {
      blocked_edges.push_back({r + 1, c + j});
    }
  }
  if ((unresolved_edges.size() == 1) and (blocked_edges.size() == 1)) {
    auto [mr, mc] = blocked_edges[0];
    int direction = mr == r ? -1 : 1;
    int vr = mr == r ? mr : mr + 1;
    int vc = mc - 1;
    int hr = mr + direction;
    while ((hr != h_edges.size()) and (hr != -1)) {
      if ((v_edges[vr][vc] == v_edges[vr][vc + 1]) and
          (v_edges[vr][vc] == 'C')) {
        if (h_edges[hr][mc] == 'C') {
          blocked_edges.clear();
          break;
        }
        if (h_edges[hr][mc] == 'U') {
          break;
        }
      } else {
        break;
      }
      vr += direction;
      hr += direction;
    }
  }
  if ((unresolved_edges.size() == 1) and (blocked_edges.size() == 0)) {
    auto [mr, mc] = unresolved_edges[0];
    h_edges[mr][mc] = 'B';
    return true;
  }
  return false;
}

void solve_part2(int size, std::vector<std::vector<char>> &h_edges,
                 std::vector<std::vector<char>> &v_edges) {
  std::vector<std::vector<std::vector<bool>>> h_check_map(
      size,
      std::vector<std::vector<bool>>(size + 1, std::vector<bool>(size, false)));
  std::vector<std::vector<std::vector<bool>>> v_check_map(
      size + 1,
      std::vector<std::vector<bool>>(size, std::vector<bool>(size, false)));

  for (int i = 1; i < size; i++) {
    for (int c = 0; c < size; c++) {
      for (int r = 0; r + i < size; r++) {
        int hc = c + 1;
        int vr = r + 1;
        if ((h_edges[r][hc] == h_edges[r + i][hc]) and
            (h_edges[r][hc] == 'C')) {
          if (check_assign_vertical(vr, c, i, v_edges, h_edges, v_check_map)) {
            return;
          }
        }
      }
    }
    for (int r = 0; r < size; r++) {
      for (int c = 0; c + i < size; c++) {
        int hc = c + 1;
        int vr = r + 1;
        if ((v_edges[vr][c] == v_edges[vr][c + i]) and
            (v_edges[vr][c] == 'C')) {
          if (check_assign_horizontal(r, hc, i, h_edges, v_edges,
                                      h_check_map)) {
            return;
          }
        }
      }
    }
  }
}

bool check_unresolved(int size, const std::vector<std::vector<char>> &h_edges,
                      const std::vector<std::vector<char>> &v_edges) {
  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size + 1; c++) {
      if (h_edges[r][c] == 'U') {
        return true;
      }
    }
  }
  for (int r = 0; r < size + 1; r++) {
    for (int c = 0; c < size; c++) {
      if (v_edges[r][c] == 'U') {
        return true;
      }
    }
  }

  return false;
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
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

  while (check_unresolved(size, h_edges, v_edges)) {
    solve_part1(size, h_edges, v_edges);
    solve_part2(size, h_edges, v_edges);
  }

  std::vector<std::vector<char>> output_matrix(size,
                                               std::vector<char>(size, '.'));
  for (int r = 0; r < size; r++) {
    for (int c = 0; c < size; c++) {
      parse_output_char(r, c, output_matrix, h_edges, v_edges);
    }
  }
  Printer::print_matrix(output_matrix);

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
