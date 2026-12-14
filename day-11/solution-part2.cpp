#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <algorithm>
#include <fstream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

struct Instruction {
  int mult = 1;
  long add = 0;
  int check_mult = 0;
  long check_num = 0;
};

using Range = std::pair<long, long>;
using RangeCollection = std::vector<Range>;

RangeCollection forward_step(const RangeCollection &ranges,
                             const Instruction &inst) {
  RangeCollection out_ranges;

  for (const auto &[low, high] : ranges) {
    if (inst.check_mult == 0) {
      if (inst.mult == -1) {
        out_ranges.push_back({inst.add - high, inst.add - low});
      } else {
        out_ranges.push_back({low + inst.add, high + inst.add});
      }
    } else if (inst.check_mult == 1) {
      long new_low = std::max(low, inst.check_num + 1);
      long new_high = std::min(high, inst.check_num);

      if (new_low <= high) {
        if (inst.mult == -1) {
          out_ranges.push_back({inst.add - high, inst.add - new_low});
        } else {
          out_ranges.push_back({new_low + inst.add, high + inst.add});
        }
      }
      if (low <= new_high) {
        out_ranges.push_back({low, new_high});
      }
    } else {
      long new_low = std::max(low, inst.check_num);
      long new_high = std::min(high, inst.check_num - 1);

      if (new_low <= high) {
        out_ranges.push_back({new_low, high});
      }
      if (low <= new_high) {
        if (inst.mult == -1) {
          out_ranges.push_back({inst.add - new_high, inst.add - low});
        } else {
          out_ranges.push_back({low + inst.add, new_high + inst.add});
        }
      }
    }
  }

  std::sort(out_ranges.begin(), out_ranges.end());
  RangeCollection merged;

  int range_count = out_ranges.size();
  if (range_count == 0) {
    return merged;
  }

  merged.push_back(out_ranges[0]);
  for (int i = 1; i < range_count; i++) {
    if (out_ranges[i].first <= merged.back().second + 1) {
      merged.back().second =
          std::max(merged.back().second, out_ranges[i].second);
    } else {
      merged.push_back(out_ranges[i]);
    }
  }

  return merged;
}

bool range_check(const RangeCollection &ranges, long in_step) {
  auto range_upper = [](long in_step, const Range &range) {
    return in_step < range.first;
  };
  auto higher_range =
      std::upper_bound(ranges.begin(), ranges.end(), in_step, range_upper);

  if (higher_range == ranges.begin()) {
    return false;
  }
  long range_max = (higher_range - 1)->second;
  return in_step <= range_max;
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

void backward_step(const std::vector<long> &possible_values,
                   const Instruction &inst,
                   const RangeCollection &valid_ranges,
                   std::vector<long> &next_values) {
  next_values.clear();
  next_values.reserve(possible_values.size() * 2);
  for (const long value : possible_values) {
    long result = (value - inst.add) * inst.mult;
    if (inst.check_mult == 0) {
      next_values.push_back(result);
    } else if (inst.check_mult == 1) {
      if ((result > inst.check_num) and (range_check(valid_ranges, result))) {
        next_values.push_back(result);
      }
      if ((value <= inst.check_num) and (range_check(valid_ranges, value))) {
        next_values.push_back(value);
      }
    } else {
      if ((result < inst.check_num) and (range_check(valid_ranges, result))) {
        next_values.push_back(result);
      }
      if ((value >= inst.check_num) and (range_check(valid_ranges, value))) {
        next_values.push_back(value);
      }
    }
  }
}

int main() {
  ScopedTimer timer;
  constexpr long TARGET = 2026;

  std::ifstream file_stream(Constants::TEST_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::vector<Instruction> instructions = parse_input(file_stream);
  int instruction_count = instructions.size();
  long limit = std::accumulate(instructions.begin(), instructions.end(), TARGET,
                               [](long value, const Instruction &inst) {
                                 return value + std::abs(inst.add);
                               });

  std::vector<RangeCollection> valid_ranges_steps(instruction_count + 1);
  valid_ranges_steps[0] = {{-limit, limit}};
  for (int i = 0; i < instruction_count; i++) {
    valid_ranges_steps[i + 1] =
        forward_step(valid_ranges_steps[i], instructions[i]);
  }

  std::vector<long> possible_values = {TARGET};
  std::vector<long> next_values;
  for (int i = instruction_count - 1; i >= 0; i--) {
    const Instruction &inst = instructions[i];
    const RangeCollection &valid_ranges = valid_ranges_steps[i];

    backward_step(possible_values, inst, valid_ranges, next_values);
    std::swap(possible_values, next_values);
    if (possible_values.empty()) {
      break;
    }
  }

  std::cout << possible_values.size() << std::endl;

  return 0;
}
