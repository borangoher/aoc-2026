#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <queue>
#include <unordered_map>

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::unordered_map<char, int> distance_map = {
      {'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
  };
  std::unordered_map<char, int> count_map;
  std::priority_queue<int> distance_pq;

  char current_char;
  while (file_stream.get(current_char)) {
    count_map[current_char]++;
  }
  count_map.erase('\n');
  file_stream.close();

  int distance = 0;
  for (const auto &map_pair : count_map) {
    distance += (map_pair.second - 1) * 6;
    distance_pq.push(distance_map[map_pair.first]);
  }

  int position = 6; // starts at 'r'
  while (!distance_pq.empty()) {
    int diff = position - distance_pq.top();
    distance += 6 - diff;
    position -= diff;
    distance_pq.pop();
  }

  std::cout << distance << std::endl;

  return 0;
}
