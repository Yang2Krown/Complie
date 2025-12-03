#include "Utils.h"
#include <sstream>
<<<<<<< HEAD
#include <cstdint>
=======
<<<<<<< HEAD
#include <cstdint>
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8

std::string join(const std::vector<std::string>& parts, const std::string& sep) {
  std::ostringstream oss;
  for (size_t i = 0; i < parts.size(); ++i) {
    if (i) oss << sep;
    oss << parts[i];
  }
  return oss.str();
}

std::string leftPad(const std::string& s, size_t width) {
  if (s.size() >= width) return s;
  return std::string(width - s.size(), ' ') + s;
}

std::string rightPad(const std::string& s, size_t width) {
  if (s.size() >= width) return s;
  return s + std::string(width - s.size(), ' ');
}
<<<<<<< HEAD
=======
<<<<<<< HEAD
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8

static uint32_t nextCodepoint(const std::string& s, size_t& i) {
  unsigned char c = (unsigned char)s[i];
  if (c < 0x80) { return s[i++]; }
  uint32_t cp = 0; int len = 0;
  if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; len = 2; }
  else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; len = 3; }
  else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; len = 4; }
  else { i++; return c; }
  for (int j = 1; j < len && i + j < s.size(); ++j) cp = (cp << 6) | (s[i + j] & 0x3F);
  i += len; return cp;
}

size_t displayWidth(const std::string& s) {
  size_t i = 0; size_t w = 0;
  while (i < s.size()) {
    uint32_t cp = nextCodepoint(s, i);
    if (cp < 0x80) w += 1;
    else if ((cp >= 0x1100 && cp <= 0x115F) || (cp >= 0x2E80 && cp <= 0xA4CF) ||
             (cp >= 0xAC00 && cp <= 0xD7A3) || (cp >= 0xF900 && cp <= 0xFAFF) ||
             (cp >= 0xFE10 && cp <= 0xFE6F) || (cp >= 0xFF00 && cp <= 0xFF60) ||
             (cp >= 0xFFE0 && cp <= 0xFFE6)) {
      w += 2; // East Asian wide
    } else {
      w += 1;
    }
  }
  return w;
}

std::string padRightDisplay(const std::string& s, size_t width) {
  size_t w = displayWidth(s);
  if (w >= width) return s;
  return s + std::string(width - w, ' ');
}
<<<<<<< HEAD
=======
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
