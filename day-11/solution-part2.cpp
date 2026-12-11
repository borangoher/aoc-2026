#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <string>
#include <unordered_set>
#include <vector>

struct Instruction {
  int mult = 1;
  long add = 0;
  int check_mult = 0;
  long check_num = 0;
};

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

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

  std::reverse(instructions.begin(), instructions.end());
  std::unordered_set<long> possible_values = {2026};
  std::unordered_set<long> next_values;
  for (const auto &inst : instructions) {
    for (const auto &value : possible_values) {
      long result = (value - inst.add) * inst.mult;
      if (inst.check_mult == 0) {
        next_values.insert(result);
      } else if (inst.check_mult == 1) {
        if (result > inst.check_num) {
          next_values.insert(result);
        }
        if (value <= inst.check_num) {
          next_values.insert(value);
        }
      } else {
        if (result < inst.check_num) {
          next_values.insert(result);
        }
        if (value >= inst.check_num) {
          next_values.insert(value);
        }
      }
    }
    possible_values = next_values;
    next_values.clear();
  }

  std::cout << possible_values.size() << std::endl;

  return 0;
}
