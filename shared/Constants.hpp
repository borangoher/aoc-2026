#pragma once
#include <string_view>

namespace Constants {
using namespace std::string_view_literals;

inline constexpr const char *input_file_name = "input.txt";
inline constexpr const char *test_file_name = "input-test.txt";

inline constexpr std::string_view file_open_error =
    "Could not open input file. It must be in the current directory."sv;
} // namespace Constants
