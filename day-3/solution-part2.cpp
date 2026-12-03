#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <unordered_map>
#include <vector>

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

  std::vector<std::pair<int, int>> point_array;
  std::unordered_map<std::pair<int, int>, bool, IntPairHash> point_map;

  int row = 0;
  std::string line;
  while (std::getline(file_stream, line)) {
    int len = line.size();
    for (int col = 0; col < len; col++) {
      if (line[col] == '#') {
        point_array.push_back({row, col});
        point_map[{row, col}] = true;
      }
    }
    row++;
  }

  int count = 0;
  int len = point_array.size();
  for (int i = 0; i < len; i++) {
    for (int j = i; j < len; j++) {
      int diff_x = point_array[j].second - point_array[i].second;
      int diff_y = point_array[j].first - point_array[i].first;
      if (diff_x > 0) {
        std::pair<int, int> target1 = {point_array[i].first + diff_x,
                                       point_array[i].second - diff_y};
        std::pair<int, int> target2 = {point_array[j].first + diff_x,
                                       point_array[j].second - diff_y};
        if (point_map[target1] && point_map[target2]) {
          count++;
        }
      }
    }
  }

  std::cout << count << std::endl;

  return 0;
}
