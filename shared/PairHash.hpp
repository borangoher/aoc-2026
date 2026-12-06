#pragma once
#include <string>

struct IntPairHash {
  std::size_t operator()(const std::pair<int, int> &p) const noexcept {
    return (static_cast<std::size_t>(static_cast<uint32_t>(p.first)) << 32) |
           static_cast<std::size_t>(static_cast<uint32_t>(p.second));
  }
};

struct CharPairHash {
  std::size_t operator()(const std::pair<char, char> &p) const noexcept {
    return (static_cast<std::size_t>(static_cast<unsigned char>(p.first))
            << 8) |
           static_cast<std::size_t>(static_cast<unsigned char>(p.second));
  }
};
