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
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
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
