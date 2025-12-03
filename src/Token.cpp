#include "Token.h"
#include <sstream>

std::string tokenTypeName(TokenType t) {
  switch (t) {
    case TokenType::ID: return "id";
    case TokenType::NUM: return "num";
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
    case TokenType::ROP: return "rop";
    case TokenType::OR_V: return "v";
    case TokenType::XOR_CARET: return "xor";
    case TokenType::AND_CONJ: return "∧";
    case TokenType::NOT_NEG: return "¬";
    case TokenType::UNKNOWN: return "非法";
    case TokenType::END: return "#";
  }
  return "?";
}

std::string formatTokenRow(int index, const Token& tk) {
  std::ostringstream oss;
  std::string typeStr = tokenTypeName(tk.type);
  if (tk.type == TokenType::ROP) typeStr = tk.lexeme;
  oss << index << "\t" << typeStr << "\t" << tk.lexeme
      << "\t" << tk.line << ":" << tk.col;
  return oss.str();
}
