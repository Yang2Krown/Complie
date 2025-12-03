#pragma once
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>

std::string join(const std::vector<std::string>& parts, const std::string& sep);
std::string leftPad(const std::string& s, size_t width);
std::string rightPad(const std::string& s, size_t width);
<<<<<<< HEAD
size_t displayWidth(const std::string& s);
std::string padRightDisplay(const std::string& s, size_t width);
=======
<<<<<<< HEAD
size_t displayWidth(const std::string& s);
std::string padRightDisplay(const std::string& s, size_t width);
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
template <class T>
std::vector<T> setToVector(const std::unordered_set<T>& s) {
  return std::vector<T>(s.begin(), s.end());
}
template <class K, class V>
std::vector<K> mapKeys(const std::unordered_map<K, V>& m) {
  std::vector<K> v;
  v.reserve(m.size());
  for (auto& p : m) v.push_back(p.first);
  return v;
}
