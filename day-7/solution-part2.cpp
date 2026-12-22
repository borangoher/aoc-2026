#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// Unknowns without a pivot are free and left at 0.
std::vector<std::vector<double>>
solve_linear_system(std::vector<std::vector<double>> augmented_rows,
                    std::size_t num_unknowns) {
  constexpr double tolerance = 1e-9;
  auto &rows = augmented_rows;
  const std::size_t num_columns = rows.empty() ? 0 : rows[0].size();

  std::vector<std::size_t> pivot_columns;
  for (std::size_t col = 0;
       col < num_unknowns && pivot_columns.size() < rows.size(); col++) {
    const std::size_t rank = pivot_columns.size();
    std::size_t pivot = rank;
    for (std::size_t row = rank + 1; row < rows.size(); row++) {
      if (std::abs(rows[row][col]) > std::abs(rows[pivot][col])) {
        pivot = row;
      }
    }
    if (std::abs(rows[pivot][col]) < tolerance) {
      continue;
    }
    std::swap(rows[rank], rows[pivot]);

    for (std::size_t row = rank + 1; row < rows.size(); row++) {
      if (rows[row][col] == 0.0) {
        continue;
      }
      const double factor = rows[row][col] / rows[rank][col];
      for (std::size_t j = col; j < num_columns; j++) {
        rows[row][j] -= factor * rows[rank][j];
      }
    }
    pivot_columns.push_back(col);
  }

  const std::size_t num_rhs = num_columns - num_unknowns;
  std::vector<std::vector<double>> solutions(
      num_rhs, std::vector<double>(num_unknowns, 0.0));
  for (std::size_t row = pivot_columns.size(); row-- > 0;) {
    const std::size_t col = pivot_columns[row];
    for (std::size_t rhs = 0; rhs < num_rhs; rhs++) {
      double value = rows[row][num_unknowns + rhs];
      for (std::size_t j = col + 1; j < num_unknowns; j++) {
        value -= rows[row][j] * solutions[rhs][j];
      }
      solutions[rhs][col] = value / rows[row][col];
    }
  }
  return solutions;
}

struct Point {
  int x = 0;
  int y = 0;
};

struct Term {
  std::size_t index = 0;
  int coefficient = 0;
};

struct Equation {
  std::vector<Term> terms;
  Point constant;
};

Point parse_point(const std::string &text) {
  const std::size_t comma = text.find(',');
  return {std::stoi(text.substr(0, comma)), std::stoi(text.substr(comma + 1))};
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::unordered_map<std::string, std::size_t> name_indexes;
  auto index_of = [&](const std::string &name) {
    return name_indexes.try_emplace(name, name_indexes.size()).first->second;
  };

  std::vector<Equation> equations;
  std::vector<std::string> words;
  std::string line;
  while (std::getline(file_stream, line)) {
    words.clear();
    std::istringstream line_stream(line);
    std::string word;
    while (line_stream >> word) {
      words.push_back(word);
    }

    const std::size_t subject = index_of(words[0]);
    if (words[2] == "at") {
      equations.push_back({{{subject, 1}}, parse_point(words[3])});
    } else if (words[2] == "between") {
      equations.push_back(
          {{{subject, 2}, {index_of(words[3]), -1}, {index_of(words[5]), -1}},
           {}});
    } else {
      equations.push_back(
          {{{subject, 1}, {index_of(words[4]), -1}}, parse_point(words[2])});
    }
  }

  const std::size_t num_unknowns = name_indexes.size();
  std::vector<std::vector<double>> rows(
      equations.size(), std::vector<double>(num_unknowns + 2, 0.0));
  for (std::size_t row = 0; row < equations.size(); row++) {
    for (const auto &[index, coefficient] : equations[row].terms) {
      rows[row][index] += coefficient;
    }
    rows[row][num_unknowns] = equations[row].constant.x;
    rows[row][num_unknowns + 1] = equations[row].constant.y;
  }

  const auto solutions = solve_linear_system(std::move(rows), num_unknowns);
  const std::size_t target = name_indexes.at("X");
  std::cout << std::lround(solutions[0][target]) << ','
            << std::lround(solutions[1][target]) << '\n';
}
