#pragma once

#include <chrono>
#include <iostream>

struct ScopedTimer {
  std::chrono::steady_clock::time_point start;

  explicit ScopedTimer() : start(std::chrono::steady_clock::now()) {}

  ~ScopedTimer() {
    auto end = std::chrono::steady_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::microseconds>(end - start)
            .count();
    std::cout << "time elapsed: " << duration << " us\n";
  }
};
