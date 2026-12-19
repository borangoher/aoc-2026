#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <cstddef>
#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

using IdCount = std::pair<int, int>;

struct CompareCountGreater {
  bool operator()(const IdCount &lhs, const IdCount &rhs) const noexcept {
    return lhs.second > rhs.second;
  }
};

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  constexpr std::size_t top_count = 3;

  std::unordered_map<int, int> id_count_map;
  std::priority_queue<IdCount, std::vector<IdCount>, CompareCountGreater>
      count_pq;

  int input_id = 0;
  while (file_stream >> input_id) {
    id_count_map[input_id]++;
  }

  for (const auto &map_pair : id_count_map) {
    count_pq.push(map_pair);
    if (count_pq.size() > top_count) {
      count_pq.pop();
    }
  }

  long result = 1;
  for (std::size_t i = 0; i < top_count; i++) {
    IdCount top_item = count_pq.top();
    result *= top_item.first;
    count_pq.pop();
  }

  std::cout << result << '\n';
}
