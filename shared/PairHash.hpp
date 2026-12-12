#pragma once
#include <string>

struct IntPairHash {
  std::size_t operator()(const std::pair<int, int> &p) const noexcept {
    uint64_t combined =
        (static_cast<std::size_t>(static_cast<uint32_t>(p.first)) << 32) |
        static_cast<std::size_t>(static_cast<uint32_t>(p.second));
    combined ^= combined >> 30;
    combined *= 0xbf58476d1ce4e5b9ULL;
    combined ^= combined >> 27;
    combined *= 0x94d049bb133111ebULL;
    combined ^= combined >> 31;
    return static_cast<size_t>(combined);
  }
};

struct CharPairHash {
  std::size_t operator()(const std::pair<char, char> &p) const noexcept {
    return (static_cast<std::size_t>(static_cast<unsigned char>(p.first))
            << 8) |
           static_cast<std::size_t>(static_cast<unsigned char>(p.second));
  }
};
