#pragma once

#include <chrono>
#include <iostream>

class ScopedTimer {
public:
  [[nodiscard]] ScopedTimer() = default;
  ScopedTimer(const ScopedTimer &) = delete;
  ScopedTimer &operator=(const ScopedTimer &) = delete;

  ~ScopedTimer() {
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::cout << "time elapsed: "
              << std::chrono::duration_cast<std::chrono::microseconds>(elapsed)
                     .count()
              << " us\n";
  }

private:
  const std::chrono::steady_clock::time_point start =
      std::chrono::steady_clock::now();
};
