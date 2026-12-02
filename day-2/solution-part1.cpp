#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <unordered_map>

struct CharPairHash {
  std::size_t operator()(const std::pair<char, char> &p) const noexcept {
    // Pack two 8-bit chars into a single 16-bit unsigned integer
    return (static_cast<std::size_t>(static_cast<unsigned char>(p.first))
            << 8) |
           static_cast<std::size_t>(static_cast<unsigned char>(p.second));
  }
};

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::unordered_map<std::pair<char, char>, int, CharPairHash>
      color_distance_map = {
          {{'r', 'r'}, 6}, {{'r', 'o'}, 1}, {{'r', 'y'}, 2}, {{'r', 'g'}, 3},
          {{'r', 'b'}, 4}, {{'r', 'v'}, 5}, {{'o', 'r'}, 5}, {{'o', 'o'}, 6},
          {{'o', 'y'}, 1}, {{'o', 'g'}, 2}, {{'o', 'b'}, 3}, {{'o', 'v'}, 4},
          {{'y', 'r'}, 4}, {{'y', 'o'}, 5}, {{'y', 'y'}, 6}, {{'y', 'g'}, 1},
          {{'y', 'b'}, 2}, {{'y', 'v'}, 3}, {{'g', 'r'}, 3}, {{'g', 'o'}, 4},
          {{'g', 'y'}, 5}, {{'g', 'g'}, 6}, {{'g', 'b'}, 1}, {{'g', 'v'}, 2},
          {{'b', 'r'}, 2}, {{'b', 'o'}, 3}, {{'b', 'y'}, 4}, {{'b', 'g'}, 5},
          {{'b', 'b'}, 6}, {{'b', 'v'}, 1}, {{'v', 'r'}, 1}, {{'v', 'o'}, 2},
          {{'v', 'y'}, 3}, {{'v', 'g'}, 4}, {{'v', 'b'}, 5}, {{'v', 'v'}, 6},
  };

  int distance = 0;
  char last_char = 'r';
  char current_char;
  while (file_stream.get(current_char)) {
    distance += color_distance_map[{last_char, current_char}];
    last_char = current_char;
  }

  file_stream.close();

  std::cout << distance << std::endl;

  return 0;
}
