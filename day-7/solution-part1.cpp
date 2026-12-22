#include "../shared/Constants.hpp"
#include "../shared/ScopedTimer.hpp"
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct Point {
  int x = 0;
  int y = 0;
};

enum class StatementType { At, Between, From };

struct Statement {
  StatementType type = StatementType::At;
  Point point;
  std::string first;
  std::string second;
};

Point parse_point(const std::string &text) {
  const std::size_t comma = text.find(',');
  return {std::stoi(text.substr(0, comma)), std::stoi(text.substr(comma + 1))};
}

Point resolve(const std::string &name,
              std::unordered_map<std::string, Statement> &statements) {
  Statement &statement = statements.at(name);
  switch (statement.type) {
  case StatementType::At:
    return statement.point;
  case StatementType::Between: {
    const Point a = resolve(statement.first, statements);
    const Point b = resolve(statement.second, statements);
    statement = {StatementType::At, {(a.x + b.x) / 2, (a.y + b.y) / 2}, {}, {}};
    return statement.point;
  }
  case StatementType::From: {
    const Point origin = resolve(statement.first, statements);
    statement = {StatementType::At,
                 {origin.x + statement.point.x, origin.y + statement.point.y},
                 {},
                 {}};
    return statement.point;
  }
  }
  return statement.point;
}

int main() {
  ScopedTimer timer;

  std::ifstream file_stream(Constants::input_file_name);
  if (!file_stream.is_open()) {
    std::cerr << Constants::file_open_error << '\n';
    return 1;
  }

  std::unordered_map<std::string, Statement> statements;
  std::vector<std::string> words;
  std::string line;
  while (std::getline(file_stream, line)) {
    words.clear();
    std::istringstream line_stream(line);
    std::string word;
    while (line_stream >> word) {
      words.push_back(word);
    }

    if (words[2] == "at") {
      statements[words[0]] = {StatementType::At, parse_point(words[3]), {}, {}};
    } else if (words[2] == "between") {
      statements[words[0]] = {StatementType::Between, {}, words[3], words[5]};
    } else {
      statements[words[0]] = {
          StatementType::From, parse_point(words[2]), words[4], {}};
    }
  }

  const Point shovel = resolve("SHOVEL", statements);

  std::cout << shovel.x << ',' << shovel.y << '\n';
}
