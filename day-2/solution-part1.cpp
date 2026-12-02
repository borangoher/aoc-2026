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

  return 0;
}
