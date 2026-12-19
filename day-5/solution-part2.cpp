#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

constexpr int max_value = 9999;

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

int operate_limited(int start, const std::string &operation) {
  const int result = operate(start, operation);
  return result > max_value ? start : result;
}

int main() {
  ScopedTimer timer;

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

  std::array<bool, max_value + 1> points_reached{};
  points_reached[0] = true;
  int total = 0;

  std::queue<int> start_points;
  start_points.push(0);
  while (!start_points.empty()) {
    const int start = start_points.front();
    start_points.pop();

    for (const auto &op : operations) {
      const int result = operate_limited(start, op);
      bool &is_reached = points_reached[static_cast<std::size_t>(result)];
      if (!is_reached) {
        is_reached = true;
        total += result;
        start_points.push(result);
      }
    }
  }

  std::cout << total << '\n';
}
