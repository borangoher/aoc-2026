#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>

struct Instruction {
  char type = 'A';
  std::string operand1;
  std::string operand2;
};

Instruction add_coords(const std::string &c1, const std::string &c2,
                       bool halve_result) {
  int x = 0;
  int y = 0;

  int commma_idx = c1.find(',');
  x += std::stoi(c1.substr(0, commma_idx));
  y += std::stoi(c1.substr(commma_idx + 1));

  commma_idx = c2.find(',');
  x += std::stoi(c2.substr(0, commma_idx));
  y += std::stoi(c2.substr(commma_idx + 1));

  if (halve_result) {
    x /= 2;
    y /= 2;
  }

  return {'A', std::to_string(x) + ',' + std::to_string(y)};
}

Instruction compute_instruction(
    const std::string &key,
    std::unordered_map<std::string, Instruction> &instruction_map) {
  const Instruction ins = instruction_map[key];
  if (ins.type == 'A') {
    return ins;
  } else if (ins.type == 'B') {
    instruction_map[key] = add_coords(
        compute_instruction(ins.operand1, instruction_map).operand1,
        compute_instruction(ins.operand2, instruction_map).operand1, true);
    return instruction_map[key];
  } else {
    instruction_map[key] = add_coords(
        ins.operand1,
        compute_instruction(ins.operand2, instruction_map).operand1, false);
    return instruction_map[key];
  }
}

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
  std::unordered_map<std::string, Instruction> instruction_map;
  while (std::getline(file_stream, line)) {
    words.clear();

    std::stringstream ss(line);
    while (std::getline(ss, word, ' ')) {
      words.push_back(word);
    }

    if (words[2][0] == 'a') {
      instruction_map[words[0]] = {'A', words[3]};
    } else if (words[2][0] == 'b') {
      instruction_map[words[0]] = {'B', words[3], words[5]};
    } else {
      instruction_map[words[0]] = {'F', words[2], words[4]};
    }
  }

  Instruction result = compute_instruction("SHOVEL", instruction_map);

  std::cout << result.operand1 << std::endl;

  return 0;
}
