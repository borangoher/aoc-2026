#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <string>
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

    // std::cout << line << std::endl;
    // std::cout << "mult: " << current_inst.mult << ", add: " <<
    // current_inst.add
    //           << ", check_mult: " << current_inst.check_mult
    //           << ", check_num: " << current_inst.check_num << std::endl;
    // std::cout << std::endl;
    instructions.push_back(current_inst);
    words.clear();
  }

  long acc = 2026;
  for (const auto &inst : instructions) {
    if (inst.check_mult == 0) {
      acc = inst.mult * acc + inst.add;
    } else if (inst.check_mult == 1) {
      if (acc > inst.check_num) {
        acc = inst.mult * acc + inst.add;
      }
    } else {
      if (acc < inst.check_num) {
        acc = inst.mult * acc + inst.add;
      }
    }
  }

  std::cout << acc << std::endl;

  return 0;
}
