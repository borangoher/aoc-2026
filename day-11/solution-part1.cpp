#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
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

int main() {
  ScopedTimer timer;
  constexpr long start_value = 2026;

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

  long acc = start_value;
  for (const auto &instruction : instructions) {
    if (instruction.applies_to(acc)) {
      acc = instruction.apply(acc);
    }
  }

  std::cout << acc << '\n';
}
