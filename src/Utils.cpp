#include "Utils.h"
#include <sstream>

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
