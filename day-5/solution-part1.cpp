#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <numeric>
#include <queue>
#include <string>
#include <unordered_set>
#include <vector>

int to_octal(int n) {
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
    return to_octal(start);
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

int main() {
  ScopedTimer timer;

  constexpr std::size_t num_rounds = 3;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::vector<std::string> operations;
  std::string button;
  while (file_stream >> button) {
    operations.push_back(button.substr(1, button.size() - 2));
  }

  std::unordered_set<int> points_reached = {0};
  std::queue<int> start_points;
  start_points.push(0);
  for (std::size_t round = 0; round < num_rounds; round++) {
    const std::size_t step_size = start_points.size();
    for (std::size_t i = 0; i < step_size; i++) {
      const int start = start_points.front();
      start_points.pop();

      for (const auto &op : operations) {
        const int result = operate(start, op);

        if (points_reached.insert(result).second) {
          start_points.push(result);
        }
      }
    }
  }

  const int total =
      std::accumulate(points_reached.begin(), points_reached.end(), 0);

  std::cout << total << '\n';
}
