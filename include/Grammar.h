#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

enum class NonTerm { S, E, START };

struct Production {
  int left; 
  std::vector<int> right;
};

struct Grammar {
  std::vector<std::string> termNames;
  std::vector<std::string> nonTermNames;
  std::vector<Production> prods;
  int startNonTerm;
};

struct Item { int prodId; int dot; };
struct State { std::vector<Item> items; };

struct FirstFollow {
  std::unordered_map<int, std::unordered_set<int>> first;
  std::unordered_map<int, std::unordered_set<int>> follow;
};

Grammar buildGrammar();
FirstFollow computeFirstFollow(const Grammar& g);
std::vector<State> buildLR0(const Grammar& g, std::unordered_map<int, std::unordered_map<int,int>>& go);
