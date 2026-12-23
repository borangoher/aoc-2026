#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

enum class Condition { Always, Greater, Less };

struct Instruction {
  bool negates_acc = false;
  long constant = 0;
  Condition condition = Condition::Always;
  long threshold = 0;

  bool applies_to(long acc) const {
    switch (condition) {
    case Condition::Always:
      return true;
    case Condition::Greater:
      return acc > threshold;
    case Condition::Less:
      return acc < threshold;
    }
    return false;
  }

  long apply(long acc) const {
    return negates_acc ? constant - acc : acc + constant;
  }
};

Instruction parse_instruction(const std::string &line) {
  std::istringstream line_stream(line);
  std::vector<std::string> words;
  std::string word;
  while (line_stream >> word) {
    words.push_back(word);
  }

  Instruction instruction;
  instruction.negates_acc = words[2] != "acc";
  instruction.constant =
      std::stol(instruction.negates_acc ? words[2] : words[4]);
  if (words.size() == 9) {
    instruction.condition =
        words[7] == ">" ? Condition::Greater : Condition::Less;
    instruction.threshold = std::stol(words[8]);
  }
  return instruction;
}

constexpr long lowest = std::numeric_limits<long>::lowest();
constexpr long highest = std::numeric_limits<long>::max();

struct Range {
  long low = 0;
  long high = 0;

  auto operator<=>(const Range &) const = default;
};

using RangeCollection = std::vector<Range>;

RangeCollection merge_ranges(RangeCollection ranges) {
  std::sort(ranges.begin(), ranges.end());
  RangeCollection merged;

  for (const auto &range : ranges) {
    if (!merged.empty() && range.low <= merged.back().high + 1) {
      merged.back().high = std::max(merged.back().high, range.high);
    } else {
      merged.push_back(range);
    }
  }

  return merged;
}

std::optional<Range> intersect(const Range &a, const Range &b) {
  const long low = std::max(a.low, b.low);
  const long high = std::min(a.high, b.high);
  if (low > high) {
    return std::nullopt;
  }
  return Range{low, high};
}

Range undo(const Instruction &instruction, const Range &range) {
  if (instruction.negates_acc) {
    return {instruction.constant - range.high,
            instruction.constant - range.low};
  }
  return {range.low - instruction.constant, range.high - instruction.constant};
}

Range applied_range(const Instruction &instruction) {
  switch (instruction.condition) {
  case Condition::Always:
    return {lowest, highest};
  case Condition::Greater:
    return {instruction.threshold + 1, highest};
  case Condition::Less:
    return {lowest, instruction.threshold - 1};
  }
  return {lowest, highest};
}

std::optional<Range> skipped_range(const Instruction &instruction) {
  switch (instruction.condition) {
  case Condition::Always:
    return std::nullopt;
  case Condition::Greater:
    return Range{lowest, instruction.threshold};
  case Condition::Less:
    return Range{instruction.threshold, highest};
  }
  return std::nullopt;
}

RangeCollection backward_step(const RangeCollection &ranges,
                              const Instruction &instruction) {
  const Range applied = applied_range(instruction);
  const std::optional<Range> skipped = skipped_range(instruction);

  RangeCollection found;
  for (const Range &range : ranges) {
    if (const auto before = intersect(undo(instruction, range), applied)) {
      found.push_back(*before);
    }
    if (skipped) {
      if (const auto unchanged = intersect(range, *skipped)) {
        found.push_back(*unchanged);
      }
    }
  }

  return merge_ranges(std::move(found));
}

int main() {
  ScopedTimer timer;
  constexpr long target_value = 2026;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::vector<Instruction> instructions;
  std::string line;
  while (std::getline(file_stream, line)) {
    instructions.push_back(parse_instruction(line));
  }

  RangeCollection ranges = {{target_value, target_value}};
  for (auto it = instructions.rbegin(); it != instructions.rend(); ++it) {
    ranges = backward_step(ranges, *it);
    if (ranges.empty()) {
      break;
    }
  }

  const long answer = std::accumulate(
      ranges.begin(), ranges.end(), 0L, [](long total, const Range &range) {
        return total + range.high - range.low + 1;
      });
  std::cout << answer << '\n';
}
