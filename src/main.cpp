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
  std::cout << rightPad("序号", 6) << rightPad("类型", 12) << rightPad("词素", 16) << rightPad("位置", 10) << "\n";
  for (size_t i = 0; i < tokens.size(); ++i) {
    std::string pos = std::to_string(tokens[i].line) + ":" + std::to_string(tokens[i].col);
    std::cout << rightPad(std::to_string((int)i), 6)
              << rightPad(tokenTypeName(tokens[i].type), 12)
              << rightPad(tokens[i].lexeme, 16)
              << rightPad(pos, 10)
              << "\n";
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
  }

  Parser parser(slr);
  auto res = parser.parse(tokens);

  std::cout << "\n分析过程:\n";
  std::cout << rightPad("状态栈", 24) << rightPad("输入串", 40) << rightPad("动作", 24) << "\n";
  for (auto& st : res.steps) {
    std::cout << rightPad(st.stackStr, 24)
              << rightPad(st.inputStr, 40)
              << rightPad(st.actionStr, 24)
              << "\n";
  }
  if (res.accepted) std::cout << "\nSuccess!\n";
  else std::cout << "\nFailed.\n";
  for (auto& e : res.errors) std::cout << e << "\n";
  return 0;
}
