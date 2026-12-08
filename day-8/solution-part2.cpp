#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <cmath>
#include <fstream>
#include <string>

char char_at_idx(const std::string &seed, long idx) {
  while (idx > seed.size()) {
    long step_size = std::ceil(std::sqrt(2 * (idx - seed.size()) + 0.25) - 0.5);
    long step_triangle = ((step_size * (step_size + 1)) / 2) + seed.size();
    long step_end_index = step_size + step_triangle;
    idx = step_end_index - idx;
  }

  return seed[idx - 1];
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::string line;
  std::getline(file_stream, line);
  int delim_idx = line.find(':');
  std::string seed = line.substr(delim_idx + 2);

  std::getline(file_stream, line);
  delim_idx = line.find(':');
  int pass_start = std::stoi(line.substr(delim_idx + 2));

  std::getline(file_stream, line);
  delim_idx = line.find(':');
  int pass_len = std::stoi(line.substr(delim_idx + 2));

  file_stream.close();

  long pass_start_mod = 1e14 + pass_start;

  for (int i = 0; i < pass_len; i++) {
    std::cout << char_at_idx(seed, pass_start_mod + i);
  }

  std::cout << std::endl;

  return 0;
}
