#include "Token.h"
#include <sstream>

std::string tokenTypeName(TokenType t) {
  switch (t) {
    case TokenType::ID: return "ID";
    case TokenType::NUM: return "NUM";
    case TokenType::BOOL_TRUE: return "True";
    case TokenType::BOOL_FALSE: return "False";
    case TokenType::IF: return "if";
    case TokenType::THEN: return "then";
    case TokenType::ELSE: return "else";
    case TokenType::WHILE: return "while";
    case TokenType::DO: return "do";
    case TokenType::PLUS: return "+";
    case TokenType::MINUS: return "-";
    case TokenType::MUL: return "*";
    case TokenType::DIV: return "/";
    case TokenType::LPAREN: return "(";
    case TokenType::RPAREN: return ")";
    case TokenType::SEMI: return ";";
    case TokenType::ASSIGN: return ":=";
    case TokenType::ROP: return "关系运算符";
    case TokenType::OR_V: return "v";
<<<<<<< HEAD
    case TokenType::XOR_CARET: return "xor";
    case TokenType::AND_CONJ: return "^";
    case TokenType::NOT_NEG: return "!";
    case TokenType::UNKNOWN: return "非法";
=======
    case TokenType::XOR_CARET: return "^";
    case TokenType::AND_CONJ: return "&";
    case TokenType::NOT_NEG: return "!";
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
    case TokenType::END: return "#";
  }
  return "?";
}

std::string formatTokenRow(int index, const Token& tk) {
  std::ostringstream oss;
  oss << index << "\t" << tokenTypeName(tk.type) << "\t" << tk.lexeme
      << "\t" << tk.line << ":" << tk.col;
  return oss.str();
}
