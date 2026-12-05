#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <numeric>
#include <unordered_set>

int intToOctalInt(int n) {
  int octal = 0;
  int place = 1;

  while (n != 0) {
    int remainder = n % 8;
    octal += remainder * place;
    n /= 8;
    place *= 10;
  }

  return octal;
}

int operate(int start, const std::string &operation) {
  if (operation[0] == '*') {
    return start * std::stoi(operation.substr(1));
  }
  if (operation[0] == '/') {
    return start / std::stoi(operation.substr(1));
  }
  if (operation[0] == 'o') {
    return intToOctalInt(start);
  }
  if (operation[0] == 'b') {
    return start / 10;
  }
  if (operation.size() == 1) {
    return start * 10 + std::stoi(operation);
  }
  std::string start_str = std::to_string(start);
  std::replace(start_str.begin(), start_str.end(), operation[0], operation[3]);
  return std::stoi(start_str);
}

int operate_limited(int start, const std::string &operation) {
  int result = operate(start, operation);
  return result > 9999 ? start : result;
}

struct IntPairHash {
  std::size_t operator()(const std::pair<int, int> &p) const noexcept {
    return (static_cast<std::size_t>(static_cast<uint32_t>(p.first)) << 32) |
           static_cast<std::size_t>(static_cast<uint32_t>(p.second));
  }
};

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::string line;
  std::getline(file_stream, line);
  file_stream.close();

  std::vector<std::string> operations;
  int idx_start = -1;
  for (int i = 0; i < line.size(); i++) {
    if (line[i] == '[') {
      idx_start = i;
    } else if (line[i] == ']') {
      operations.push_back(line.substr(idx_start + 1, i - idx_start - 1));
    }
  }

  std::unordered_map<std::pair<int, int>, int, IntPairHash> result_map;
  std::unordered_set<int> start_points = {0};
  int sp_size = 1;
  std::unordered_set<int> collection;

  while (true) {
    for (const auto &start : start_points) {
      for (int j = 0; j < operations.size(); j++) {
        if (result_map.count({start, j})) {
          collection.insert(result_map.at({start, j}));
        } else {
          int result = operate_limited(start, operations[j]);
          result_map[{start, j}] = result;
          collection.insert(result);
        }
      }
    }
    std::copy(collection.begin(), collection.end(),
              std::inserter(start_points, start_points.end()));
    collection.clear();

    if (sp_size == start_points.size()) {
      break;
    } else {
      sp_size = start_points.size();
    }
  }

  int total = std::accumulate(start_points.begin(), start_points.end(), 0);
  std::cout << total << std::endl;

  return 0;
}
