#pragma once
#include <iostream>
#include <utility>
#include <vector>

namespace Printer {
template <typename Row>
void print_matrix(const std::vector<Row> &matrix) {
  std::cout << '\n';
  for (const auto &row : matrix) {
    for (const auto &elem : row) {
      std::cout << elem << ' ';
    }
    std::cout << '\n';
  }
  std::cout << '\n';
}

template <typename T1, typename T2>
void print_pair(const std::pair<T1, T2> &pair) {
  std::cout << '(' << pair.first << ", " << pair.second << ") ";
}
} // namespace Printer
