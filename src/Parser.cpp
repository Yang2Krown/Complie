#include "Parser.h"
#include "Utils.h"
#include <sstream>
#include <Token.h>

static int mapTokenToTerm(const SlrTable& t, const Token& tk) {
  static std::unordered_map<TokenType,int> m = {
    {TokenType::ID,0},{TokenType::NUM,1},{TokenType::BOOL_TRUE,2},{TokenType::BOOL_FALSE,3},
    {TokenType::IF,4},{TokenType::THEN,5},{TokenType::ELSE,6},{TokenType::WHILE,7},{TokenType::DO,8},
    {TokenType::PLUS,9},{TokenType::MINUS,10},{TokenType::MUL,11},{TokenType::DIV,12},
    {TokenType::LPAREN,13},{TokenType::RPAREN,14},{TokenType::SEMI,15},{TokenType::ASSIGN,16},
    {TokenType::ROP,17},{TokenType::OR_V,18},{TokenType::XOR_CARET,19},{TokenType::AND_CONJ,20},{TokenType::NOT_NEG,21},
    {TokenType::END,22}
  };
  return m[tk.type];
}

Parser::Parser(const SlrTable& table) : table(table) {}

Parser::Result Parser::parse(const std::vector<Token>& tokens) {
  Result r;
  std::vector<int> stateStack; stateStack.push_back(0);
  std::vector<int> symStack;
  size_t i = 0; size_t guard = 0;
  while (i < tokens.size()) {
    int a = mapTokenToTerm(table, tokens[i]);
    int s = stateStack.back();
    auto itRow = table.action.find(s);
    Action act = Action{ActionKind::Error,-1};
    if (itRow != table.action.end()) {
      auto itCell = itRow->second.find(a);
      if (itCell != itRow->second.end()) act = itCell->second;
    }
    std::ostringstream stackSS; 
    std::vector<std::string> sstates; for (int st : stateStack) sstates.push_back(std::to_string(st));
    stackSS << join(sstates, ",") << " | ";
    std::vector<std::string> sinput;
    for (size_t k = i; k < tokens.size() && k < i+10; ++k) sinput.push_back(tokens[k].lexeme);
    std::string inStr = join(sinput, " ");
    ParseStep step;
    step.stackStr = stackSS.str();
    step.inputStr = inStr;
    if (act.kind == ActionKind::Shift) {
      step.actionStr = "移进 " + std::to_string(act.target) + " ，读入 '" + tokens[i].lexeme + "'";
      r.steps.push_back(step);
      symStack.push_back(a);
      stateStack.push_back(act.target);
      ++i;
    } else if (act.kind == ActionKind::Reduce) {
      const auto& p = table.prods[act.target];
      step.actionStr = "归约 产生式#" + std::to_string(act.target);
      r.reductions.push_back(act.target);
      r.steps.push_back(step);
      size_t popCount = p.right.size();
      for (size_t k = 0; k < popCount; ++k) { if (!symStack.empty()) symStack.pop_back(); if (!stateStack.empty()) stateStack.pop_back(); }
      int s2 = stateStack.back();
      int next = -1;
      auto itGoRow = table.go.find(s2);
      if (itGoRow != table.go.end()) {
        auto itGo = itGoRow->second.find(p.left);
        if (itGo != itGoRow->second.end()) next = itGo->second;
      }
      if (next == -1) {
        r.errors.push_back("归约后转移错误");
        break;
      }
      symStack.push_back(p.left);
      stateStack.push_back(next);
    } else if (act.kind == ActionKind::Accept) {
      step.actionStr = "接受";
      r.steps.push_back(step);
      r.accepted = true;
      break;
    } else {
      std::vector<std::string> expected;
      for (auto& kv : table.action[s]) if (kv.second.kind != ActionKind::Error) expected.push_back(table.termNames[kv.first]);
      std::ostringstream msg;
      msg << "语法错误 位置 " << tokens[i].line << ":" << tokens[i].col << "，读到 '" << tokens[i].lexeme << "'，期望 {" << join(expected, ", ") << "}";
      r.errors.push_back(msg.str());
      step.actionStr = "错误";
      r.steps.push_back(step);
      ++i;
      if (++guard > 10000) break;
    }
  }
  return r;
}
