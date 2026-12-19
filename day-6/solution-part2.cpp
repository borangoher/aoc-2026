#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
  ScopedTimer timer;

  constexpr int target = 2026;
  std::unordered_map<int, std::pair<int, int>> coords = {
      {1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};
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

  std::unordered_map<int, int> distances = {{target, 0}};
  std::queue<int> node_queue;
  node_queue.push(target);

  while (!node_queue.empty()) {
    const int current = node_queue.front();
    node_queue.pop();

    const int next_distance = distances.at(current) + 1;
    for (const int neighbor : neighbors.at(current)) {
      if (distances.try_emplace(neighbor, next_distance).second) {
        node_queue.push(neighbor);
      }
    }
  }

  std::vector<int> us, vs;
  for (const auto &[k, p] : coords) {
    const auto &[px, py] = p;
    const int d = distances.at(k);
    const int u = px + py, v = px - py;
    us.push_back(u - d);
    us.push_back(u + d);
    vs.push_back(v - d);
    vs.push_back(v + d);
  }

  for (int u : us) {
    for (int v : vs) {
      if ((u - v) % 2 != 0)
        continue;
      const int x = (u + v) / 2, y = (u - v) / 2;

      bool ok = true;
      for (const auto &[k, p] : coords) {
        if (std::abs(x - p.first) + std::abs(y - p.second) !=
            distances.at(k)) {
          ok = false;
          break;
        }
      }
      if (ok) {
        std::cout << x << "," << y << '\n';
        return 0;
      }
    }
  }
}
