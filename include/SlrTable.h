#pragma once
#include "Grammar.h"
#include <string>
#include <unordered_map>
#include <unordered_set>

enum class ActionKind { Shift, Reduce, Accept, Error };

struct Action {
  ActionKind kind{ActionKind::Error};
  int target{-1};
};

struct SlrTable {
  std::unordered_map<int, std::unordered_map<int, Action>> action;
  std::unordered_map<int, std::unordered_map<int, int>> go;
  std::vector<State> states;
  std::vector<std::string> termNames;
  std::vector<std::string> nonTermNames;
  std::vector<Production> prods;
  std::unordered_map<int, std::unordered_set<int>> follow;
  std::vector<std::string> actionConflicts;
};

SlrTable buildSlrTable(const Grammar& g);
