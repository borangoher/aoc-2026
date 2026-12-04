#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  int total = 0;
  std::string line;
  std::string pattern;
  std::string next;
  while (std::getline(file_stream, line)) {
    int len = line.size();
    int next_index = -1;
    int pattern_size = 0;
    pattern.erase();
    next.erase();

    std::cout << "input: " << line << ", ";

    for (int idx = 0; idx < len; idx++) {
      char current_char = line[idx];
      bool skip = current_char == '?' && pattern_size == 0;
      if (!skip) {
        next.push_back(current_char);
        next_index++;
        char next_char = next[next_index];
        char pattern_char = pattern[next_index % pattern_size];
        bool match = next_char == '?' or pattern_char == '?' or
                     next_char == pattern_char;
        if (pattern_char == '?' and next_char != '?') {
          int ni_dec = next_index - pattern_size;
          while (ni_dec > 0) {
            match =
                match and (next[ni_dec] == '?' or next_char == next[ni_dec]);
            ni_dec -= pattern_size;
          }
        }
        if (!match) {
          char next_end = next[0];
          char pattern_end = pattern[pattern_size - 1];
          bool ends_match =
              next_end == '?' or pattern_end == '?' or next_end == pattern_end;
          if (ends_match && next_index > 0) {
            pattern.push_back(next_end);
            pattern_size++;
            idx -= next_index;
            next.erase();
            next_index = -1;
          } else {
            pattern.append(next);
            pattern_size += next_index + 1;
            next.erase();
            next_index = -1;
          }
        }
      }
    }

    std::cout << "pattern: " << pattern << std::endl;
    total += pattern_size == 0 ? 1 : pattern_size;
  }

  std::cout << std::endl;
  std::cout << total << std::endl;

  return 0;
}
