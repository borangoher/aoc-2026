#include "../shared/Printer.hpp"
#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <string>
#include <vector>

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

void add_neighbors(int r, int c, int r_size, int c_size,
                   std::vector<std::vector<bool>> &visited,
                   std::queue<std::pair<int, int>> &search_queue,
                   const std::vector<std::vector<char>> &region) {
  if (r != 0 and !visited[r - 1][c] and region[r - 1][c] != '#') {
    search_queue.push({r - 1, c});
    visited[r - 1][c] = true;
  }
  if (r != r_size - 1 and !visited[r + 1][c] and region[r + 1][c] != '#') {
    search_queue.push({r + 1, c});
    visited[r + 1][c] = true;
  }
  if (c != 0 and !visited[r][c - 1] and region[r][c - 1] != '#') {
    search_queue.push({r, c - 1});
    visited[r][c - 1] = true;
  }
  if (c != c_size - 1 and !visited[r][c + 1] and region[r][c + 1] != '#') {
    search_queue.push({r, c + 1});
    visited[r][c + 1] = true;
  }
}

int bfs(const std::vector<std::vector<char>> &region, int start_r,
        int start_c) {
  int r_size = region.size();
  int c_size = region[0].size();

  std::queue<std::pair<int, int>> search_queue;
  search_queue.push({start_r, start_c});

  std::vector<std::vector<bool>> visited(r_size,
                                         std::vector<bool>(c_size, false));

  int step = 0;
  while (!search_queue.empty()) {
    int step_size = search_queue.size();

    for (int i = 0; i < step_size; i++) {
      auto [r, c] = search_queue.front();
      if (region[r][c] == 'S') {
        return step;
      }
      search_queue.pop();
      add_neighbors(r, c, r_size, c_size, visited, search_queue, region);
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
    int total_steps = 0;
    // Printer::print_matrix(mat);
    std::vector<std::pair<int, int>> start_indices = get_start_indices(mat);
    for (const auto &[r, c] : start_indices) {
      int steps = bfs(mat, r, c);
      // std::cout << "Start Point: (" << r << ", " << c << "). "
      //           << "Steps: " << steps << "." << std::endl;
      total_steps += steps;
    }
    // std::cout << "Total Steps: " << total_steps << "." << std::endl;
    result *= total_steps;
  }

  std::cout << "Result: " << result << "." << std::endl;

  return 0;
}
