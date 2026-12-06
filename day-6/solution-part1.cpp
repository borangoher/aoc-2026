#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::string line;
  std::string token;
  std::vector<int> link_nodes;
  std::unordered_map<int, std::vector<int>> neighbors;
  std::unordered_map<int, int> count_map;
  while (std::getline(file_stream, line)) {
    link_nodes.clear();
    int dash_idx = line.find('-');
    int first_node = std::stoi(line.substr(0, dash_idx));
    std::stringstream ss(line.substr(dash_idx + 1));

    while (std::getline(ss, token, ',')) {
      link_nodes.push_back(std::stoi(token));
    }

    for (const auto &node : link_nodes) {
      neighbors[node].push_back(first_node);
      neighbors[first_node].push_back(node);
      count_map[first_node]++;
      count_map[node]++;
    }
  }

  std::queue<int> corners;
  std::unordered_map<int, bool> visited;
  for (const auto &count : count_map) {
    if (count.second == 2) {
      corners.push(count.first);
      visited[count.first] = true;
    }
  }

  int current = -1;
  while (!corners.empty()) {
    current = corners.front();
    corners.pop();

    for (const auto &neighbor : neighbors[current]) {
      if (!visited[neighbor]) {
        visited[neighbor] = true;
        corners.push(neighbor);
      }
    }
  }

  std::cout << current << std::endl;

  return 0;
}
