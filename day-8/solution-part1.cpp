#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <algorithm>
#include <fstream>
#include <string>

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << std::endl;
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
  seed.resize(pass_start * 2, '.');
  while (res_len < pass_start + pass_len) {
    std::reverse_copy(seed.begin() + ext_len - 1,
                      seed.begin() + 2 * ext_len - 1, seed.begin() + res_len);
    res_len += ext_len;
    ext_len++;
  }

  std::cout << seed.substr(pass_start, pass_len) << std::endl;

  return 0;
}
