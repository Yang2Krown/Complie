#include "Parser.h"
#include "Utils.h"
#include <sstream>
#include <Token.h>

static int mapTokenToTerm(const SlrTable& t, const Token& tk) {
<<<<<<< HEAD
=======
<<<<<<< HEAD
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  std::string name = tokenTypeName(tk.type);
  for (int i = 0; i < (int)t.termNames.size(); ++i) {
    if (t.termNames[i] == name) return i;
  }
  return -1;
<<<<<<< HEAD
=======
=======
  static std::unordered_map<TokenType,int> m = {
    {TokenType::ID,0},{TokenType::NUM,1},{TokenType::BOOL_TRUE,2},{TokenType::BOOL_FALSE,3},
    {TokenType::IF,4},{TokenType::THEN,5},{TokenType::ELSE,6},{TokenType::WHILE,7},{TokenType::DO,8},
    {TokenType::PLUS,9},{TokenType::MINUS,10},{TokenType::MUL,11},{TokenType::DIV,12},
    {TokenType::LPAREN,13},{TokenType::RPAREN,14},{TokenType::SEMI,15},{TokenType::ASSIGN,16},
    {TokenType::ROP,17},{TokenType::OR_V,18},{TokenType::XOR_CARET,19},{TokenType::AND_CONJ,20},{TokenType::NOT_NEG,21},
    {TokenType::END,22}
  };
  return m[tk.type];
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
}

Parser::Parser(const SlrTable& table) : table(table) {}

Parser::Result Parser::parse(const std::vector<Token>& tokens) {
  Result r;
  std::vector<int> stateStack; stateStack.push_back(0);
  std::vector<int> symStack;
<<<<<<< HEAD
  std::vector<std::string> dispStack;
  size_t i = 0; size_t guard = 0;
  int Tn = (int)table.termNames.size();
  int ropIdx = -1; for (int ti = 0; ti < Tn; ++ti) if (table.termNames[ti] == "rop") { ropIdx = ti; break; }
  int idIdx = -1; for (int ti = 0; ti < Tn; ++ti) if (table.termNames[ti] == "id") { idIdx = ti; break; }
  int numIdx = -1; for (int ti = 0; ti < Tn; ++ti) if (table.termNames[ti] == "num") { numIdx = ti; break; }
=======
  size_t i = 0; size_t guard = 0;
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  while (i < tokens.size()) {
    int a = mapTokenToTerm(table, tokens[i]);
    int s = stateStack.back();
    auto itRow = table.action.find(s);
    Action act = Action{ActionKind::Error,-1};
<<<<<<< HEAD
    if (a >= 0 && itRow != table.action.end()) {
=======
<<<<<<< HEAD
    if (a >= 0 && itRow != table.action.end()) {
=======
    if (itRow != table.action.end()) {
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
      auto itCell = itRow->second.find(a);
      if (itCell != itRow->second.end()) act = itCell->second;
    }
    std::ostringstream stackSS; 
    std::vector<std::string> sstates; for (int st : stateStack) sstates.push_back(std::to_string(st));
<<<<<<< HEAD
    stackSS << join(sstates, ",");
    // 符号栈以 # 开头
    std::vector<std::string> ssymbols; ssymbols.push_back("#");
    for (auto &nm : dispStack) ssymbols.push_back(nm);
    std::vector<std::string> sinput;
    for (size_t k = i; k < tokens.size(); ++k) sinput.push_back(tokens[k].lexeme);
    std::string inStr = join(sinput, " ");
    ParseStep step;
=======
<<<<<<< HEAD
    stackSS << join(sstates, ",");
    // 符号栈以 # 开头
    std::vector<std::string> ssymbols; ssymbols.push_back("#");
    int T = (int)table.termNames.size();
    for (int sym : symStack) {
      if (sym < T) ssymbols.push_back(table.termNames[sym]);
      else ssymbols.push_back(table.nonTermNames[sym - T]);
    }
=======
    stackSS << join(sstates, ",") << " | ";
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
    std::vector<std::string> sinput;
    for (size_t k = i; k < tokens.size() && k < i+10; ++k) sinput.push_back(tokens[k].lexeme);
    std::string inStr = join(sinput, " ");
    ParseStep step;
<<<<<<< HEAD
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
    step.stateStackStr = stackSS.str();
    step.symbolStackStr = join(ssymbols, " ");
    step.inputStr = inStr;
    if (a < 0) {
      step.actionStr = "lex_err";
      step.gotoStr = "";
      r.steps.push_back(step);
      std::ostringstream msg;
      msg << "词法错误 位置 " << tokens[i].line << ":" << tokens[i].col << "，非法字符 '" << tokens[i].lexeme << "'";
      r.errors.push_back(msg.str());
      ++i;
      continue;
    }
<<<<<<< HEAD
    auto prodToString = [&](int pid){
      const auto& p = table.prods[pid];
      int T = (int)table.termNames.size();
      std::ostringstream oss;
      oss << (p.left - T >= 0 ? table.nonTermNames[p.left - T] : table.termNames[p.left]) << " -> ";
      for (size_t j = 0; j < p.right.size(); ++j) {
        int sym = p.right[j];
        oss << (sym < T ? table.termNames[sym] : table.nonTermNames[sym - T]);
        if (j + 1 < p.right.size()) oss << " ";
      }
      return oss.str();
    };
    if (act.kind == ActionKind::Shift) {
      step.actionStr = "S" + std::to_string(act.target);
      step.gotoStr = "";
      r.steps.push_back(step);
      symStack.push_back(a);
      if (a == ropIdx || a == idIdx || a == numIdx) dispStack.push_back(tokens[i].lexeme); else dispStack.push_back(table.termNames[a]);
=======
    if (act.kind == ActionKind::Shift) {
      step.actionStr = "S" + std::to_string(act.target);
      step.gotoStr = "";
=======
    step.stackStr = stackSS.str();
    step.inputStr = inStr;
    if (act.kind == ActionKind::Shift) {
      step.actionStr = "移进 " + std::to_string(act.target) + " ，读入 '" + tokens[i].lexeme + "'";
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
      r.steps.push_back(step);
      symStack.push_back(a);
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
      stateStack.push_back(act.target);
      ++i;
    } else if (act.kind == ActionKind::Reduce) {
      const auto& p = table.prods[act.target];
<<<<<<< HEAD
      step.actionStr = "r" + std::to_string(act.target) + " (" + prodToString(act.target) + ")";
      r.reductions.push_back(act.target);
      r.steps.push_back(step);
      size_t popCount = p.right.size();
      std::string newDisp;
      if (popCount > 0 && dispStack.size() >= popCount) {
        std::vector<std::string> popped(dispStack.end() - popCount, dispStack.end());
        newDisp = join(popped, " ");
      }
      for (size_t k = 0; k < popCount; ++k) { if (!symStack.empty()) symStack.pop_back(); if (!dispStack.empty()) dispStack.pop_back(); if (!stateStack.empty()) stateStack.pop_back(); }
=======
<<<<<<< HEAD
      step.actionStr = "r" + std::to_string(act.target);
=======
      step.actionStr = "归约 产生式#" + std::to_string(act.target);
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
      r.reductions.push_back(act.target);
      r.steps.push_back(step);
      size_t popCount = p.right.size();
      for (size_t k = 0; k < popCount; ++k) { if (!symStack.empty()) symStack.pop_back(); if (!stateStack.empty()) stateStack.pop_back(); }
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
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
<<<<<<< HEAD
      step.gotoStr = std::to_string(next);
      r.steps.back().gotoStr = step.gotoStr;
      symStack.push_back(p.left);
      if (!newDisp.empty()) dispStack.push_back(newDisp); else dispStack.push_back(table.nonTermNames[p.left - Tn]);
=======
<<<<<<< HEAD
      step.gotoStr = std::to_string(next);
      r.steps.back().gotoStr = step.gotoStr;
      symStack.push_back(p.left);
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
      stateStack.push_back(next);
    } else if (act.kind == ActionKind::Accept) {
      step.actionStr = "acc";
      step.gotoStr = "";
<<<<<<< HEAD
=======
=======
      symStack.push_back(p.left);
      stateStack.push_back(next);
    } else if (act.kind == ActionKind::Accept) {
      step.actionStr = "接受";
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
      r.steps.push_back(step);
      r.accepted = true;
      break;
    } else {
      std::vector<std::string> expected;
<<<<<<< HEAD
      for (auto& kv : table.action[s]) {
        expected.push_back(table.termNames[kv.first]);
      }
      std::ostringstream msg;
      msg << "语法错误 位置 " << tokens[i].line << ":" << tokens[i].col << "，读到 '" << tokens[i].lexeme << "'，期望 {" << join(expected, ", ") << "}";
      r.errors.push_back(msg.str());
      step.actionStr = "error";
      step.gotoStr = "";
=======
      for (auto& kv : table.action[s]) if (kv.second.kind != ActionKind::Error) expected.push_back(table.termNames[kv.first]);
      std::ostringstream msg;
      msg << "语法错误 位置 " << tokens[i].line << ":" << tokens[i].col << "，读到 '" << tokens[i].lexeme << "'，期望 {" << join(expected, ", ") << "}";
      r.errors.push_back(msg.str());
<<<<<<< HEAD
      step.actionStr = "error";
      step.gotoStr = "";
=======
      step.actionStr = "错误";
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
      r.steps.push_back(step);
      ++i;
      if (++guard > 10000) break;
    }
  }
  return r;
}
