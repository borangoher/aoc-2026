#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <unordered_map>

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  int total = 0;
  std::string line;
  std::unordered_map<int, char> check_resolution;
  while (std::getline(file_stream, line)) {
    int start_pos = 0;
    while (line[start_pos] == '?') {
      start_pos++;
    }

    int len = 1;
    for (int i = start_pos + len; i < line.size(); i++) {
      int check_idx = ((i - start_pos) % len) + start_pos;
      if (line[check_idx] == '?' and line[i] != '?') {
        if (check_resolution.count(check_idx) > 0) {
          if (check_resolution[check_idx] != line[i]) {
            len++;
            check_resolution.clear();
            i = start_pos - 1;
          }
        } else {
          check_resolution[check_idx] = line[i];
        }
      } else if (line[i] != '?' and line[i] != line[check_idx]) {
        len++;
        check_resolution.clear();
        i = start_pos - 1;
      }
    }

    total += len;
  }

  std::cout << total << std::endl;

  return 0;
}
