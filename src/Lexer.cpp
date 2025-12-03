#include "Lexer.h"
#include <cctype>

Lexer::Lexer(const std::string& s) : src(s) {}

char Lexer::peek() const { return pos < src.size() ? src[pos] : '\0'; }
<<<<<<< HEAD
char Lexer::peekAt(size_t off) const { return (pos + off) < src.size() ? src[pos + off] : '\0'; }
=======
char Lexer::peekNext() const { return (pos + 1) < src.size() ? src[pos + 1] : '\0'; }
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
char Lexer::get() { char c = peek(); if (c) { ++pos; if (c == '\n') { ++line; col = 1; } else { ++col; } } return c; }
bool Lexer::eof() const { return pos >= src.size(); }
void Lexer::skipWhitespace() { while (!eof()) { char c = peek(); if (c==' '||c=='\t'||c=='\r'||c=='\n') get(); else break; } }
bool Lexer::match(char c) { if (peek()==c) { get(); return true; } return false; }

Token Lexer::makeToken(TokenType type, const std::string& lexeme, int l, int c) { return Token{type, lexeme, l, c}; }

const std::unordered_set<std::string>& Lexer::symbolTable() const { return symbols; }

std::vector<Token> Lexer::tokenize() {
  std::vector<Token> out;
  while (!eof()) {
    skipWhitespace();
    if (eof()) break;
    int l = line, c = col;
    char ch = peek();
    if (std::isalpha(static_cast<unsigned char>(ch))) {
      std::string lex;
      while (std::isalnum(static_cast<unsigned char>(peek()))) lex.push_back(get());
      if (lex == "if") out.push_back(makeToken(TokenType::IF, lex, l, c));
      else if (lex == "then") out.push_back(makeToken(TokenType::THEN, lex, l, c));
      else if (lex == "else") out.push_back(makeToken(TokenType::ELSE, lex, l, c));
      else if (lex == "while") out.push_back(makeToken(TokenType::WHILE, lex, l, c));
      else if (lex == "do") out.push_back(makeToken(TokenType::DO, lex, l, c));
<<<<<<< HEAD
      else if (lex == "True" || lex == "true") out.push_back(makeToken(TokenType::BOOL_TRUE, lex, l, c));
      else if (lex == "False" || lex == "false") out.push_back(makeToken(TokenType::BOOL_FALSE, lex, l, c));
      else if (lex == "not") out.push_back(makeToken(TokenType::NOT_NEG, "¬", l, c));
=======
      else if (lex == "True") out.push_back(makeToken(TokenType::BOOL_TRUE, lex, l, c));
      else if (lex == "False") out.push_back(makeToken(TokenType::BOOL_FALSE, lex, l, c));
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
      else if (lex == "v") out.push_back(makeToken(TokenType::OR_V, lex, l, c));
      else { symbols.insert(lex); out.push_back(makeToken(TokenType::ID, lex, l, c)); }
    } else if (std::isdigit(static_cast<unsigned char>(ch))) {
      std::string lex;
      while (std::isdigit(static_cast<unsigned char>(peek()))) lex.push_back(get());
<<<<<<< HEAD
      if (peek() == '.' && std::isdigit(static_cast<unsigned char>(peekAt(1)))) {
=======
      if (peek() == '.' && std::isdigit(static_cast<unsigned char>(peekNext()))) {
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
        lex.push_back(get());
        while (std::isdigit(static_cast<unsigned char>(peek()))) lex.push_back(get());
      }
      out.push_back(makeToken(TokenType::NUM, lex, l, c));
    } else {
      if (ch == ':') {
        get();
        if (match('=')) out.push_back(makeToken(TokenType::ASSIGN, ":=", l, c));
        else out.push_back(makeToken(TokenType::ROP, ":", l, c));
      } else if (ch == '>') {
        get();
        if (match('=')) out.push_back(makeToken(TokenType::ROP, ">=", l, c));
        else out.push_back(makeToken(TokenType::ROP, ">", l, c));
      } else if (ch == '<') {
        get();
        if (match('=')) out.push_back(makeToken(TokenType::ROP, "<=", l, c));
        else out.push_back(makeToken(TokenType::ROP, "<", l, c));
      } else if (ch == '=') {
        get();
        if (match('=')) out.push_back(makeToken(TokenType::ROP, "==", l, c));
        else out.push_back(makeToken(TokenType::ROP, "=", l, c));
      } else if (ch == '!') {
        get();
        if (match('=')) out.push_back(makeToken(TokenType::ROP, "!=", l, c));
<<<<<<< HEAD
        else out.push_back(makeToken(TokenType::NOT_NEG, "¬", l, c));
      } else if ((unsigned char)ch == 0xC2 && (unsigned char)peekAt(1) == 0xAC) { // UTF-8 '¬'
        get(); get();
        out.push_back(makeToken(TokenType::NOT_NEG, "¬", l, c));
      } else if (ch == '^') { get(); out.push_back(makeToken(TokenType::AND_CONJ, "^", l, c)); }
      else if ((unsigned char)ch == 0xE2 && (unsigned char)peekAt(1) == 0x88 && (unsigned char)peekAt(2) == 0xA7) { // UTF-8 '∧'
        get(); get(); get();
        out.push_back(makeToken(TokenType::AND_CONJ, "∧", l, c));
      }
=======
        else out.push_back(makeToken(TokenType::NOT_NEG, "!", l, c));
<<<<<<< HEAD
      } else if (ch == '^') { get(); out.push_back(makeToken(TokenType::AND_CONJ, "^", l, c)); }
      else if (ch == '&') { get(); out.push_back(makeToken(TokenType::ROP, "&", l, c)); }
=======
      } else if (ch == '^') { get(); out.push_back(makeToken(TokenType::XOR_CARET, "^", l, c)); }
      else if (ch == '&') { get(); out.push_back(makeToken(TokenType::AND_CONJ, "&", l, c)); }
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
      else if (ch == '+') { get(); out.push_back(makeToken(TokenType::PLUS, "+", l, c)); }
      else if (ch == '-') { get(); out.push_back(makeToken(TokenType::MINUS, "-", l, c)); }
      else if (ch == '*') { get(); out.push_back(makeToken(TokenType::MUL, "*", l, c)); }
      else if (ch == '/') { get(); out.push_back(makeToken(TokenType::DIV, "/", l, c)); }
      else if (ch == '(') { get(); out.push_back(makeToken(TokenType::LPAREN, "(", l, c)); }
      else if (ch == ')') { get(); out.push_back(makeToken(TokenType::RPAREN, ")", l, c)); }
      else if (ch == ';') { get(); out.push_back(makeToken(TokenType::SEMI, ";", l, c)); }
      else if (ch == '\v') { get(); out.push_back(makeToken(TokenType::OR_V, "v", l, c)); }
<<<<<<< HEAD
      else { std::string s(1, ch); get(); out.push_back(makeToken(TokenType::UNKNOWN, s, l, c)); }
=======
<<<<<<< HEAD
      else { std::string s(1, ch); get(); out.push_back(makeToken(TokenType::UNKNOWN, s, l, c)); }
=======
      else { std::string s(1, ch); get(); out.push_back(makeToken(TokenType::ROP, s, l, c)); }
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
    }
  }
  out.push_back(makeToken(TokenType::END, "#", line, col));
  return out;
}
