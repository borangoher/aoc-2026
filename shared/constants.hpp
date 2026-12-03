#pragma once
#include <filesystem>
#include <string_view>

namespace Constants {
inline const std::filesystem::path INPUT_FILE_NAME = "input.txt";
inline const std::filesystem::path TEST_FILE_NAME = "input-test.txt";
inline constexpr std::string_view FILE_OPEN_ERROR =
    "Could not open input file. input.txt must be in cwd.";
} // namespace Constants
