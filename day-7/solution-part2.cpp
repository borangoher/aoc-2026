#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::vector<int> solveLinearSystem(const std::vector<std::vector<int>> &Ain,
                                   const std::vector<int> &bin) {
  int n = Ain.size();

  // Convert inputs to double
  std::vector<std::vector<double>> A(n);
  for (int i = 0; i < n; ++i) {
    A[i].assign(Ain[i].begin(), Ain[i].end());
  }
  std::vector<double> b(bin.begin(), bin.end());

  // Forward elimination with partial pivoting
  for (int i = 0; i < n; ++i) {
    int maxRow = i;
    for (int k = i + 1; k < n; ++k) {
      if (std::abs(A[k][i]) > std::abs(A[maxRow][i])) {
        maxRow = k;
      }
    }
    std::swap(A[i], A[maxRow]);
    std::swap(b[i], b[maxRow]);

    if (std::abs(A[i][i]) < 1e-3) {
      std::cout << "SINGULAR?" << std::endl;
    }

    for (int k = i + 1; k < n; ++k) {
      double factor = A[k][i] / A[i][i];
      for (int j = i; j < n; ++j) {
        A[k][j] -= factor * A[i][j];
      }
      b[k] -= factor * b[i];
    }
  }

  // Back substitution
  std::vector<double> x(n);
  for (int i = n - 1; i >= 0; --i) {
    double sum = b[i];
    for (int j = i + 1; j < n; ++j) {
      sum -= A[i][j] * x[j];
    }
    x[i] = sum / A[i][i];
  }

  // Convert result back to int (round to nearest)
  std::vector<int> result(n);
  for (int i = 0; i < n; ++i) {
    result[i] = static_cast<int>(std::lround(x[i]));
  }
  return result;
}

struct Instruction {
  char type = 'A';
  std::string operand1;
  std::string operand2;
};

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::string line;
  std::string word;
  std::vector<std::string> words;
  std::unordered_map<std::string, Instruction> instruction_map;
  std::unordered_map<std::string, int> key_index_map;
  int key_index = 0;
  while (std::getline(file_stream, line)) {
    words.clear();

    std::stringstream ss(line);
    while (std::getline(ss, word, ' ')) {
      words.push_back(word);
    }

    if (words[2][0] == 'a') {
      instruction_map[words[0]] = {'A', words[3]};
      if (key_index_map.try_emplace(words[0], key_index).second) {
        key_index++;
      }
    } else if (words[2][0] == 'b') {
      instruction_map[words[0]] = {'B', words[3], words[5]};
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
      instruction_map[words[0]] = {'F', words[2], words[4]};
      if (key_index_map.try_emplace(words[0], key_index).second) {
        key_index++;
      }
      if (key_index_map.try_emplace(words[4], key_index).second) {
        key_index++;
      }
    }
  }
  key_index--;

  std::vector<std::vector<int>> A_mat(key_index + 1,
                                      std::vector<int>(key_index + 1, 0));
  for (int i = 0; i < key_index + 1; i++) {
    A_mat[i][i] = 1;
  }
  std::vector<int> b_vec_x(key_index + 1, 1);
  std::vector<int> b_vec_y(key_index + 1, 1);
  for (const auto &inst_pair : instruction_map) {
    int idx = key_index_map[inst_pair.first];

    if (inst_pair.second.type == 'A') {
      int comma_idx = inst_pair.second.operand1.find(',');
      b_vec_x[idx] = std::stoi(inst_pair.second.operand1.substr(0, comma_idx));
      b_vec_y[idx] = std::stoi(inst_pair.second.operand1.substr(comma_idx + 1));
    } else if (inst_pair.second.type == 'B') {
      int between_idx_1 = key_index_map[inst_pair.second.operand1];
      int between_idx_2 = key_index_map[inst_pair.second.operand2];
      A_mat[idx][idx] = 2;
      A_mat[idx][between_idx_1] = -1;
      A_mat[idx][between_idx_2] = -1;
      b_vec_x[idx] = 0;
      b_vec_y[idx] = 0;
    } else {
      int from_idx = key_index_map[inst_pair.second.operand2];
      A_mat[idx][from_idx] = -1;
      int comma_idx = inst_pair.second.operand1.find(',');
      b_vec_x[idx] = std::stoi(inst_pair.second.operand1.substr(0, comma_idx));
      b_vec_y[idx] = std::stoi(inst_pair.second.operand1.substr(comma_idx + 1));
    }
  }

  std::vector<int> x_vec_x = solveLinearSystem(A_mat, b_vec_x);
  std::vector<int> x_vec_y = solveLinearSystem(A_mat, b_vec_y);

  int target_idx = key_index_map["X"];
  std::cout << x_vec_x[target_idx] << ", " << x_vec_y[target_idx] << std::endl;

  return 0;
}
