#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
  ScopedTimer timer;

  int target = 2026;
  std::unordered_map<int, std::pair<int, int>> coords = {
      {1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};
  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << std::endl;
    return 1;
  }

  std::string line;
  std::string token;
  std::vector<int> link_nodes;
  std::unordered_map<int, std::vector<int>> neighbors;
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
    }
  }

  std::queue<int> node_queue;
  int step_size = 1;
  int step = 1;
  std::unordered_map<int, bool> visited;
  std::unordered_map<int, int> distances;
  node_queue.push(target);
  visited[target] = true;

  while (!node_queue.empty()) {
    int current = node_queue.front();
    node_queue.pop();
    step_size--;

    for (const auto &neighbor : neighbors[current]) {
      if (!visited[neighbor]) {
        visited[neighbor] = true;
        node_queue.push(neighbor);
        if (neighbor < 4) {
          distances[neighbor] = step;
        }
      }
    }

    if (step_size == 0) {
      step++;
      step_size = node_queue.size();
    }
  }

  std::vector<int> us, vs;
  for (const auto &[k, d] : distances) {
    const auto &[px, py] = coords.at(k);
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
      for (const auto &[k, d] : distances) {
        const auto &p = coords.at(k);
        if (std::abs(x - p.first) + std::abs(y - p.second) != d) {
          ok = false;
          break;
        }
      }
      if (ok) {
        std::cout << x << "," << y << std::endl;
        return 0;
      }
    }
  }

  return 0;
}
