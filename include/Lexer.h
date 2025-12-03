#pragma once
#include "Token.h"
#include <string>
#include <vector>
#include <unordered_set>

class Lexer {
public:
  explicit Lexer(const std::string& src);
  std::vector<Token> tokenize();
  const std::unordered_set<std::string>& symbolTable() const;
private:
  std::string src;
  size_t pos{0};
  int line{1};
  int col{1};
  std::unordered_set<std::string> symbols;
  char peek() const;
<<<<<<< HEAD
  char peekAt(size_t off) const;
=======
  char peekNext() const;
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  char get();
  bool eof() const;
  void skipWhitespace();
  bool match(char c);
  Token makeToken(TokenType type, const std::string& lexeme, int l, int c);
};
