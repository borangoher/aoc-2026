#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Instruction {
  int mult = 1;
  long add = 0;
  int check_mult = 0;
  long check_num = 0;
};

using Range = std::pair<long, long>;
using RangeCollection = std::vector<Range>;

RangeCollection merge_ranges(RangeCollection ranges) {
  std::sort(ranges.begin(), ranges.end());
  RangeCollection merged;

  for (const auto &range : ranges) {
    if ((!merged.empty()) and (range.first <= merged.back().second + 1)) {
      merged.back().second = std::max(merged.back().second, range.second);
    } else {
      merged.push_back(range);
    }
  }

  return merged;
}

RangeCollection backward_step(const RangeCollection &ranges,
                              const Instruction &inst, long limit) {
  long cond_low = -limit;
  long cond_high = limit;
  if (inst.check_mult == 1) {
    cond_low = std::max(cond_low, inst.check_num + 1);
  } else if (inst.check_mult == -1) {
    cond_high = std::min(cond_high, inst.check_num - 1);
  }

  RangeCollection found;
  for (const auto &[low, high] : ranges) {
    long pre_low = (inst.mult == 1) ? (low - inst.add) : (inst.add - high);
    long pre_high = (inst.mult == 1) ? (high - inst.add) : (inst.add - low);
    long clip_low = std::max(pre_low, cond_low);
    long clip_high = std::min(pre_high, cond_high);
    if (clip_low <= clip_high) {
      found.push_back({clip_low, clip_high});
    }

    if (inst.check_mult == 1) {
      long keep_high = std::min(high, inst.check_num);
      if (low <= keep_high) {
        found.push_back({low, keep_high});
      }
    } else if (inst.check_mult == -1) {
      long keep_low = std::max(low, inst.check_num);
      if (keep_low <= high) {
        found.push_back({keep_low, high});
      }
    }
  }

  return merge_ranges(std::move(found));
}

std::vector<Instruction> parse_input(std::ifstream &file_stream) {
  std::string line;
  std::string word;
  std::vector<std::string> words;
  std::vector<Instruction> instructions;
  while (std::getline(file_stream, line)) {
    std::stringstream ss(line);
    while (std::getline(ss, word, ' ')) {
      words.push_back(word);
    }
    Instruction current_inst;

    if (words[2][0] == 'a') {
      current_inst.mult = 1;
      current_inst.add = std::stol(words[4]);
    } else {
      current_inst.mult = -1;
      current_inst.add = std::stol(words[2]);
    }

    if (words.size() == 9) {
      if (words[7][0] == '>') {
        current_inst.check_mult = 1;
      } else {
        current_inst.check_mult = -1;
      }
      current_inst.check_num = std::stol(words[8]);
    }

    instructions.push_back(current_inst);
    words.clear();
  }

  return instructions;
}

int main() {
  ScopedTimer timer;
  constexpr long TARGET = 2026;
  constexpr long LIMIT = 1e15;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::vector<Instruction> instructions = parse_input(file_stream);

  RangeCollection ranges = {{TARGET, TARGET}};
  for (auto it = instructions.rbegin(); it != instructions.rend(); ++it) {
    ranges = backward_step(ranges, *it, LIMIT);
    if (ranges.empty()) {
      break;
    }
  }

  long answer = 0;
  for (const auto &[low, high] : ranges) {
    answer += high - low + 1;
  }
  std::cout << answer << std::endl;

  return 0;
}
