#pragma once
#include <iostream>
#include <vector>

namespace Printer {
template <typename T>
void print_matrix(const std::vector<std::vector<T>> &matrix) {
  std::cout << std::endl;
  for (const auto &row : matrix) {
    for (const auto &elem : row) {
      std::cout << elem << " ";
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
}
} // namespace Printer
