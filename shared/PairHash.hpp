#pragma once
#include <bit>
#include <cstddef>
#include <cstdint>
#include <utility>

constexpr std::size_t split_mix_64(std::uint64_t value) noexcept {
  value ^= value >> 30;
  value *= 0xbf58476d1ce4e5b9ULL;
  value ^= value >> 27;
  value *= 0x94d049bb133111ebULL;
  value ^= value >> 31;
  return static_cast<std::size_t>(value);
}

struct IntPairHash {
  std::size_t operator()(const std::pair<int, int> &p) const noexcept {
    return split_mix_64(
        (std::uint64_t{static_cast<std::uint32_t>(p.first)} << 32) |
        static_cast<std::uint32_t>(p.second));
  }
};

struct SizePairHash {
  std::size_t
  operator()(const std::pair<std::size_t, std::size_t> &p) const noexcept {
    return split_mix_64(std::rotl(std::uint64_t{p.first}, 32) ^ p.second);
  }
};
