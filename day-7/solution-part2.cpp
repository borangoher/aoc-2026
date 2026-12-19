#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <cmath>
#include <fstream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::vector<double> solveLinearSystem(const std::vector<std::vector<int>> &Ain,
                                      const std::vector<int> &bin) {
  const int m = static_cast<int>(Ain.size());                // equations
  const int n = m > 0 ? static_cast<int>(Ain[0].size()) : 0; // unknowns

  // Convert inputs to double
  std::vector<std::vector<double>> A(m);
  double maxAbs = 0.0;
  for (int i = 0; i < m; ++i) {
    A[i].assign(Ain[i].begin(), Ain[i].end());
    for (double v : A[i])
      maxAbs = std::max(maxAbs, std::abs(v));
  }
  std::vector<double> b(bin.begin(), bin.end());
  for (double v : b)
    maxAbs = std::max(maxAbs, std::abs(v));

  const double tol = 1e-12 * std::max(1.0, maxAbs);

  // colPerm[i] = original index of the unknown now in column i
  std::vector<int> colPerm(n);
  std::iota(colPerm.begin(), colPerm.end(), 0);

  // Forward elimination with full pivoting
  int rank = 0;
  for (int i = 0; i < std::min(m, n); ++i) {
    // Find the largest entry in the remaining submatrix
    int pivotRow = i, pivotCol = i;
    double best = 0.0;
    for (int r = i; r < m; ++r) {
      for (int c = i; c < n; ++c) {
        if (std::abs(A[r][c]) > best) {
          best = std::abs(A[r][c]);
          pivotRow = r;
          pivotCol = c;
        }
      }
    }
    if (best < tol)
      break; // remaining submatrix is (numerically) zero

    // Swap rows
    std::swap(A[i], A[pivotRow]);
    std::swap(b[i], b[pivotRow]);

    // Swap columns and record the permutation
    if (pivotCol != i) {
      for (int r = 0; r < m; ++r)
        std::swap(A[r][i], A[r][pivotCol]);
      std::swap(colPerm[i], colPerm[pivotCol]);
    }

    // Eliminate entries below the pivot
    for (int k = i + 1; k < m; ++k) {
      double factor = A[k][i] / A[i][i];
      for (int j = i; j < n; ++j) {
        A[k][j] -= factor * A[i][j];
      }
      b[k] -= factor * b[i];
    }
    ++rank;
  }

  // Back substitution on the rank x rank block; free variables stay 0
  std::vector<double> y(n, 0.0);
  for (int i = rank - 1; i >= 0; --i) {
    double sum = b[i];
    for (int j = i + 1; j < rank; ++j) {
      sum -= A[i][j] * y[j];
    }
    y[i] = sum / A[i][i];
  }

  std::vector<double> x(n);
  for (int i = 0; i < n; ++i) {
    x[colPerm[i]] = y[i];
  }
  return x;
}

struct Instruction {
  char type = 'A';
  std::string operand1;
  std::string operand2;
};

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << std::endl;
    return 1;
  }

  std::string line;
  std::string word;
  std::vector<std::string> words;
  std::vector<std::pair<std::string, Instruction>> instruction_vec;
  std::unordered_map<std::string, int> key_index_map;
  int key_index = 0;
  while (std::getline(file_stream, line)) {
    words.clear();

    std::stringstream ss(line);
    while (std::getline(ss, word, ' ')) {
      words.push_back(word);
    }

    if (words[2][0] == 'a') {
      instruction_vec.push_back({words[0], {'A', words[3]}});
      if (key_index_map.try_emplace(words[0], key_index).second) {
        key_index++;
      }
    } else if (words[2][0] == 'b') {
      instruction_vec.push_back({words[0], {'B', words[3], words[5]}});
      if (key_index_map.try_emplace(words[0], key_index).second) {
        key_index++;
      }
      if (key_index_map.try_emplace(words[3], key_index).second) {
        key_index++;
      }
      if (key_index_map.try_emplace(words[5], key_index).second) {
        key_index++;
      }
    } else {
      instruction_vec.push_back({words[0], {'F', words[2], words[4]}});
      if (key_index_map.try_emplace(words[0], key_index).second) {
        key_index++;
      }
      if (key_index_map.try_emplace(words[4], key_index).second) {
        key_index++;
      }
    }
  }
  key_index--;

  int eq_count = instruction_vec.size();
  std::vector<std::vector<int>> A_mat(eq_count,
                                      std::vector<int>(key_index + 1, 0));
  std::vector<int> b_vec_x(eq_count, 0);
  std::vector<int> b_vec_y(eq_count, 0);
  int row = 0;
  for (const auto &inst_pair : instruction_vec) {
    int idx = key_index_map[inst_pair.first];
    A_mat[row][idx] += 1;

    if (inst_pair.second.type == 'A') {
      int comma_idx = inst_pair.second.operand1.find(',');
      b_vec_x[row] = std::stoi(inst_pair.second.operand1.substr(0, comma_idx));
      b_vec_y[row] = std::stoi(inst_pair.second.operand1.substr(comma_idx + 1));
    } else if (inst_pair.second.type == 'B') {
      int between_idx_1 = key_index_map[inst_pair.second.operand1];
      int between_idx_2 = key_index_map[inst_pair.second.operand2];
      A_mat[row][idx] += 1;
      A_mat[row][between_idx_1] -= 1;
      A_mat[row][between_idx_2] -= 1;
      b_vec_x[row] = 0;
      b_vec_y[row] = 0;
    } else {
      int from_idx = key_index_map[inst_pair.second.operand2];
      A_mat[row][from_idx] -= 1;
      int comma_idx = inst_pair.second.operand1.find(',');
      b_vec_x[row] = std::stoi(inst_pair.second.operand1.substr(0, comma_idx));
      b_vec_y[row] = std::stoi(inst_pair.second.operand1.substr(comma_idx + 1));
    }

    row++;
  }

  std::vector<double> x_vec_x = solveLinearSystem(A_mat, b_vec_x);
  std::vector<double> x_vec_y = solveLinearSystem(A_mat, b_vec_y);

  int target_idx = key_index_map["X"];
  std::cout << x_vec_x[target_idx] << ", " << x_vec_y[target_idx] << std::endl;

  return 0;
}
