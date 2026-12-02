#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

bool compare_pair_greater(std::pair<int, int> p1, std::pair<int, int> p2) {
  return p1.second > p2.second;
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::unordered_map<int, int> id_count_map;
  std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
                      bool (*)(std::pair<int, int>, std::pair<int, int>)>
      count_pq(compare_pair_greater);

  std::string line;
  while (std::getline(file_stream, line)) {
    int current_id = std::stoi(line);

    id_count_map[current_id]++;
  }

  for (const auto &map_pair : id_count_map) {
    count_pq.push(map_pair);
    if (count_pq.size() > 3) {
      count_pq.pop();
    }
  }

  int result = 1;
  for (int i = 0; i < 3; i++) {
    std::pair<int, int> top_item = count_pq.top();
    // std::cout << top_item.first << ", " << top_item.second << std::endl;
    result *= top_item.first;
    count_pq.pop();
  }

  std::cout << result << std::endl;

  return 0;
}
