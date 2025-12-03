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

<<<<<<< HEAD
=======
<<<<<<< HEAD
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
struct OpInfo {
  int prec{0};
  bool rightAssoc{false};
};

<<<<<<< HEAD
=======
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
struct SlrTable {
  std::unordered_map<int, std::unordered_map<int, Action>> action;
  std::unordered_map<int, std::unordered_map<int, int>> go;
  std::vector<State> states;
  std::vector<std::string> termNames;
  std::vector<std::string> nonTermNames;
  std::vector<Production> prods;
  std::unordered_map<int, std::unordered_set<int>> follow;
  std::vector<std::string> actionConflicts;
<<<<<<< HEAD
  std::unordered_map<int, OpInfo> opInfo;
  std::vector<int> prodPrec;
  int resolvedConflictCount{0};
=======
<<<<<<< HEAD
  std::unordered_map<int, OpInfo> opInfo;
  std::vector<int> prodPrec;
  int resolvedConflictCount{0};
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
};

SlrTable buildSlrTable(const Grammar& g);
