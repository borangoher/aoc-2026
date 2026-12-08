#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <algorithm>
#include <fstream>
#include <string>
#include <unordered_map>

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::TEST_FILE_NAME);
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
  int pass_start = std::stoi(line.substr(delim_idx + 2)) - 1;

  std::getline(file_stream, line);
  delim_idx = line.find(':');
  int pass_len = std::stoi(line.substr(delim_idx + 2));

  file_stream.close();

  int res_len = seed.size();
  int ext_len = 1;
  seed.resize(pass_start * 10, '.');
  while (res_len < pass_start * 10 + pass_len + pass_len) {
    std::reverse_copy(seed.begin() + ext_len - 1,
                      seed.begin() + 2 * ext_len - 1, seed.begin() + res_len);
    res_len += ext_len;
    ext_len++;
  }

  std::unordered_map<std::string, int> pass_map;
  for (int i = -30; i < 400; i++) {
    pass_map[seed.substr(pass_start + i, pass_len)]++;
  }
  for (const auto &pass_pair : pass_map) {
    if (pass_pair.second > 1) {
      std::cout << pass_pair.first << ": " << pass_pair.second << std::endl;
    }
  }

  return 0;
}
