#pragma once
#include <string>
#include <vector>

enum class TokenType {
  ID,
  NUM,
  BOOL_TRUE,
  BOOL_FALSE,
  IF,
  THEN,
  ELSE,
  WHILE,
  DO,
  PLUS,
  MINUS,
  MUL,
  DIV,
  LPAREN,
  RPAREN,
  SEMI,
  ASSIGN,
  ROP,
  OR_V,
  XOR_CARET,
  AND_CONJ,
  NOT_NEG,
<<<<<<< HEAD
  UNKNOWN,
=======
<<<<<<< HEAD
  UNKNOWN,
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  END
};

struct Token {
  TokenType type;
  std::string lexeme;
  int line;
  int col;
};

std::string tokenTypeName(TokenType t);
std::string formatTokenRow(int index, const Token& tk);
