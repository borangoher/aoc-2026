#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::unordered_map<int, std::vector<int>> neighbors;
  std::string line;
  while (std::getline(file_stream, line)) {
    std::istringstream line_stream(line);
    int node = 0;
    line_stream >> node;

    char separator = '\0';
    int neighbor = 0;
    while (line_stream >> separator >> neighbor) {
      neighbors[node].push_back(neighbor);
      neighbors[neighbor].push_back(node);
    }
  }

  std::queue<int> node_queue;
  std::unordered_set<int> visited;
  for (const auto &[node, links] : neighbors) {
    if (links.size() == 2) {
      node_queue.push(node);
      visited.insert(node);
    }
  }

  int current = -1;
  while (!node_queue.empty()) {
    current = node_queue.front();
    node_queue.pop();

    for (const int neighbor : neighbors.at(current)) {
      if (visited.insert(neighbor).second) {
        node_queue.push(neighbor);
      }
    }
  }

  std::cout << current << '\n';
}
