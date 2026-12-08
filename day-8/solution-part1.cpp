#include "../shared/ScopedTimer.hpp"
#include "../shared/constants.hpp"
#include <fstream>
#include <string>

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::INPUT_FILE_NAME);
  if (!file_stream.is_open()) {
    std::cerr << Constants::FILE_OPEN_ERROR << std::endl;
    return 1;
  }

  std::string line;
  while (std::getline(file_stream, line)) {
    std::cout << line << std::endl;
  }

  std::cout << std::endl;

  return 0;
}
