#pragma once
#include "SlrTable.h"
#include "Token.h"
#include <string>
#include <vector>

struct ParseStep {
  std::string stackStr;
  std::string inputStr;
  std::string actionStr;
};

class Parser {
public:
  explicit Parser(const SlrTable& table);
  struct Result {
    bool accepted{false};
    std::vector<ParseStep> steps;
    std::vector<std::string> errors;
    std::vector<int> reductions;
  };
  Result parse(const std::vector<Token>& tokens);
private:
  SlrTable table;
};
