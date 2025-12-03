#pragma once
#include "SlrTable.h"
#include "Token.h"
#include <string>
#include <vector>

struct ParseStep {
<<<<<<< HEAD
  std::string stateStackStr;
  std::string symbolStackStr;
  std::string inputStr;
  std::string actionStr;
  std::string gotoStr;
=======
  std::string stackStr;
  std::string inputStr;
  std::string actionStr;
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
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
