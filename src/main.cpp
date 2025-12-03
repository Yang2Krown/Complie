#include "Lexer.h"
#include "Token.h"
#include "Grammar.h"
#include "SlrTable.h"
#include "Parser.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#ifdef _WIN32
#include <windows.h>
#endif

static std::string readAll(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  std::string s;
  if (!in) return s;
  in.seekg(0, std::ios::end);
  size_t n = (size_t)in.tellg();
  in.seekg(0);
  s.resize(n);
  in.read(&s[0], n);
  return s;
}

int main(int argc, char** argv) {
#ifdef _WIN32
  SetConsoleOutputCP(65001);
#endif
  if (argc < 2) {
    std::cerr << "用法: compiler <源文件.txt> [--print-table]\n";
    return 1;
  }
  bool printTable = false;
  std::string path;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    auto pos = arg.find("--print-table");
    if (pos != std::string::npos) {
      printTable = true;
      if (arg != "--print-table") path = arg.substr(0, pos);
    } else if (path.empty()) {
      path = arg;
    }
  }
  if (path.empty()) {
    std::cerr << "用法: compiler <源文件.txt> [--print-table]\n";
    return 1;
  }
  std::string src = readAll(path);
  if (src.empty()) {
    std::cerr << "无法读取源文件: " << path << "\n";
    return 1;
  }
  Lexer lex(src);
  auto tokens = lex.tokenize();

  std::cout << "词法表:\n";
<<<<<<< HEAD
  std::vector<std::array<std::string,4>> rows;
  for (size_t i = 0; i < tokens.size(); ++i) {
    rows.push_back({std::to_string((int)i), tokenTypeName(tokens[i].type), tokens[i].lexeme, std::to_string(tokens[i].line) + ":" + std::to_string(tokens[i].col)});
  }
  size_t w0 = displayWidth("序号"), w1 = displayWidth("类型"), w2 = displayWidth("词素"), w3 = displayWidth("位置");
  for (auto& r : rows) { w0 = std::max(w0, displayWidth(r[0])); w1 = std::max(w1, displayWidth(r[1])); w2 = std::max(w2, displayWidth(r[2])); w3 = std::max(w3, displayWidth(r[3])); }
  w0 += 2; w1 += 2; w2 += 2; w3 += 2;
  std::cout << padRightDisplay("序号", w0) << padRightDisplay("类型", w1) << padRightDisplay("词素", w2) << padRightDisplay("位置", w3) << "\n";
  for (auto& r : rows) {
    std::cout << padRightDisplay(r[0], w0) << padRightDisplay(r[1], w1) << padRightDisplay(r[2], w2) << padRightDisplay(r[3], w3) << "\n";
=======
  std::cout << rightPad("序号", 6) << rightPad("类型", 12) << rightPad("词素", 16) << rightPad("位置", 10) << "\n";
  for (size_t i = 0; i < tokens.size(); ++i) {
    std::string pos = std::to_string(tokens[i].line) + ":" + std::to_string(tokens[i].col);
    std::cout << rightPad(std::to_string((int)i), 6)
              << rightPad(tokenTypeName(tokens[i].type), 12)
              << rightPad(tokens[i].lexeme, 16)
              << rightPad(pos, 10)
              << "\n";
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
  }
  std::cout << "\n符号表:\n";
  std::vector<std::string> syms(lex.symbolTable().begin(), lex.symbolTable().end());
  std::sort(syms.begin(), syms.end());
  for (auto& s : syms) std::cout << s << "\n";

  auto g = buildGrammar();
  auto slr = buildSlrTable(g);
  if (printTable) {
    std::cout << "\n状态数: " << slr.states.size() << "\n";
    if (!slr.actionConflicts.empty()) {
      std::cout << "冲突:" << "\n";
      for (auto& c : slr.actionConflicts) std::cout << c << "\n";
    }
<<<<<<< HEAD
    std::cout << "已按规则消解的冲突数: " << slr.resolvedConflictCount << "\n";
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
  }

  Parser parser(slr);
  auto res = parser.parse(tokens);

  std::cout << "\n分析过程:\n";
<<<<<<< HEAD
  size_t wState = displayWidth("状态栈");
  size_t wSymbol = displayWidth("符号栈");
  size_t wInput = displayWidth("输入串");
  size_t wAct = displayWidth("ACTION");
  size_t wGo = displayWidth("GOTO");
  for (auto& st : res.steps) {
    wState = std::max(wState, displayWidth(st.stateStackStr));
    wSymbol = std::max(wSymbol, displayWidth(st.symbolStackStr));
    wInput = std::max(wInput, displayWidth(st.inputStr));
    wAct = std::max(wAct, displayWidth(st.actionStr));
    wGo = std::max(wGo, displayWidth(st.gotoStr));
  }
  wState += 2; wSymbol += 2; wInput += 2; wAct += 2; wGo += 2;
  std::cout << padRightDisplay("状态栈", wState) << padRightDisplay("符号栈", wSymbol) << padRightDisplay("输入串", wInput) << padRightDisplay("ACTION", wAct) << padRightDisplay("GOTO", wGo) << "\n";
  for (auto& st : res.steps) {
    std::cout << padRightDisplay(st.stateStackStr, wState)
              << padRightDisplay(st.symbolStackStr, wSymbol)
              << padRightDisplay(st.inputStr, wInput)
              << padRightDisplay(st.actionStr, wAct)
              << padRightDisplay(st.gotoStr, wGo)
=======
  std::cout << rightPad("状态栈", 24) << rightPad("输入串", 40) << rightPad("动作", 24) << "\n";
  for (auto& st : res.steps) {
    std::cout << rightPad(st.stackStr, 24)
              << rightPad(st.inputStr, 40)
              << rightPad(st.actionStr, 24)
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
              << "\n";
  }
  if (res.accepted) std::cout << "\nSuccess!\n";
  else std::cout << "\nFailed.\n";
  for (auto& e : res.errors) std::cout << e << "\n";
  return 0;
}
