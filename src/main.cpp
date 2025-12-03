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
<<<<<<< HEAD
#include <commdlg.h>
#endif

static std::wstring utf8ToWide(const std::string& s) {
#ifdef _WIN32
  if (s.empty()) return L"";
  int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
  std::wstring ws; ws.resize(n);
  MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &ws[0], n);
  return ws;
#else
  return std::wstring(s.begin(), s.end());
#endif
}

static std::string readAll(const std::string& path) {
#ifdef _WIN32
  std::wstring wpath = utf8ToWide(path);
  HANDLE h = CreateFileW(wpath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) return {};
  LARGE_INTEGER liSize; if (!GetFileSizeEx(h, &liSize)) { CloseHandle(h); return {}; }
  if (liSize.QuadPart <= 0) { CloseHandle(h); return {}; }
  std::string s; s.resize((size_t)liSize.QuadPart);
  DWORD readBytes = 0; BOOL ok = ReadFile(h, &s[0], (DWORD)s.size(), &readBytes, nullptr);
  CloseHandle(h);
  if (!ok) return {};
  if (readBytes < s.size()) s.resize(readBytes);
  return s;
#else
=======
#endif

static std::string readAll(const std::string& path) {
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  std::ifstream in(path, std::ios::binary);
  std::string s;
  if (!in) return s;
  in.seekg(0, std::ios::end);
  size_t n = (size_t)in.tellg();
  in.seekg(0);
  s.resize(n);
  in.read(&s[0], n);
  return s;
<<<<<<< HEAD
#endif
}

static std::string wideToUtf8(const std::wstring& ws) {
#ifdef _WIN32
  if (ws.empty()) return {};
  int size = WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), (int)ws.size(), nullptr, 0, nullptr, nullptr);
  std::string s;
  s.resize(size);
  WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), (int)ws.size(), &s[0], size, nullptr, nullptr);
  return s;
#else
  return std::string(ws.begin(), ws.end());
#endif
=======
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
}

int main(int argc, char** argv) {
#ifdef _WIN32
  SetConsoleOutputCP(65001);
#endif
<<<<<<< HEAD
  bool holdOnExit = (argc < 2);
  bool printTable = false;
  std::string path;
  if (argc >= 2) {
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
  } else {
#ifdef _WIN32
    OPENFILENAMEW ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    wchar_t fileBuf[MAX_PATH] = L"";
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = GetConsoleWindow();
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = L"文本文件 (*.txt)\0*.txt\0所有文件 (*.*)\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_EXPLORER;
    if (GetOpenFileNameW(&ofn)) {
      path = wideToUtf8(fileBuf);
    } else {
      std::cerr << "未选择文件，您也可以手动输入路径。\n请输入要分析的文件路径: ";
      std::getline(std::cin, path);
      if (path.empty()) {
        std::cerr << "未提供文件路径。可使用: compiler <源文件.txt> [--print-table]\n";
        return 1;
      }
    }
#else
    std::cerr << "用法: compiler <源文件.txt> [--print-table]\n";
    return 1;
#endif
=======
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
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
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
    std::string typeName = tokenTypeName(tokens[i].type);
    if (tokens[i].type == TokenType::ROP) typeName = tokens[i].lexeme; // 关系运算符显示具体符号
    rows.push_back({std::to_string((int)i), typeName, tokens[i].lexeme, std::to_string(tokens[i].line) + ":" + std::to_string(tokens[i].col)});
  }
  size_t w0 = displayWidth("序号"), w1 = displayWidth("类型"), w2 = displayWidth("单词值"), w3 = displayWidth("位置");
  for (auto& r : rows) { w0 = std::max(w0, displayWidth(r[0])); w1 = std::max(w1, displayWidth(r[1])); w2 = std::max(w2, displayWidth(r[2])); w3 = std::max(w3, displayWidth(r[3])); }
  w0 += 2; w1 += 2; w2 += 2; w3 += 2;
  std::cout << padRightDisplay("序号", w0) << padRightDisplay("类型", w1) << padRightDisplay("单词值", w2) << padRightDisplay("位置", w3) << "\n";
  for (auto& r : rows) {
    std::cout << padRightDisplay(r[0], w0) << padRightDisplay(r[1], w1) << padRightDisplay(r[2], w2) << padRightDisplay(r[3], w3) << "\n";
=======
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
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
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
<<<<<<< HEAD
    std::cout << "已按规则消解的冲突数: " << slr.resolvedConflictCount << "\n";
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  }

  Parser parser(slr);
  auto res = parser.parse(tokens);

  std::cout << "\n分析过程:\n";
<<<<<<< HEAD
=======
<<<<<<< HEAD
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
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
<<<<<<< HEAD
=======
=======
  std::cout << rightPad("状态栈", 24) << rightPad("输入串", 40) << rightPad("动作", 24) << "\n";
  for (auto& st : res.steps) {
    std::cout << rightPad(st.stackStr, 24)
              << rightPad(st.inputStr, 40)
              << rightPad(st.actionStr, 24)
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
              << "\n";
  }
  if (res.accepted) std::cout << "\nSuccess!\n";
  else std::cout << "\nFailed.\n";
  for (auto& e : res.errors) std::cout << e << "\n";
<<<<<<< HEAD
#ifdef _WIN32
  if (holdOnExit) {
    std::cout << "\n按回车键关闭窗口...";
    std::string __tmp; std::getline(std::cin, __tmp);
  }
#endif
=======
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  return 0;
}
