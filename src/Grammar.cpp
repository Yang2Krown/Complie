#include "Grammar.h"
#include <algorithm>
#include <queue>

static bool isTerminal(int sym, int tcount) { return sym >= 0 && sym < tcount; }
static bool isNonTerminal(int sym, int tcount) { return sym >= tcount; }

Grammar buildGrammar() {
  Grammar g;
  g.termNames = {
<<<<<<< HEAD
    "id","num","True","False","if","then","else","while","do",
    "+","-","*","/","(",")",";",":=","rop","v","∧","¬","#"
=======
    "ID","NUM","True","False","if","then","else","while","do",
<<<<<<< HEAD
    "+","-","*","/","(",")",";",":=","关系运算符","v","^","!","#"
=======
    "+","-","*","/","(",")",";",":=","关系运算符","v","^","&","!","#"
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  };
  g.nonTermNames = {"S","E","S'"};
  int T = (int)g.termNames.size();
  int NT = (int)g.nonTermNames.size();
  g.startNonTerm = T + 2;

  auto S = T + 0;
  auto E = T + 1;
  auto START = T + 2;

  auto id = 0, num = 1, True = 2, False = 3, kw_if = 4, kw_then = 5, kw_else = 6, kw_while = 7, kw_do = 8,
       plus = 9, minus = 10, mul = 11, div = 12, lparen = 13, rparen = 14, semi = 15, assign = 16, rop = 17,
<<<<<<< HEAD
       v = 18, caret = 19, conj = 19, neg = 20;
=======
<<<<<<< HEAD
       v = 18, caret = 19, conj = 19, neg = 20;
=======
       v = 18, caret = 19, conj = 20, neg = 21;
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8

  g.prods.push_back({START, {S}});
  g.prods.push_back({S, {id, assign, E}});
  g.prods.push_back({S, {kw_if, E, kw_then, S}});
  g.prods.push_back({S, {kw_if, E, kw_then, S, kw_else, S}});
  g.prods.push_back({S, {kw_while, E, kw_do, S}});
  g.prods.push_back({S, {S, semi, S}});
  g.prods.push_back({E, {E, plus, E}});
  g.prods.push_back({E, {E, minus, E}});
  g.prods.push_back({E, {E, mul, E}});
  g.prods.push_back({E, {E, div, E}});
  g.prods.push_back({E, {minus, E}});
  g.prods.push_back({E, {lparen, E, rparen}});
  g.prods.push_back({E, {id}});
  g.prods.push_back({E, {num}});
  g.prods.push_back({E, {E, rop, E}});
  g.prods.push_back({E, {E, v, E}});
<<<<<<< HEAD
=======
<<<<<<< HEAD
=======
  g.prods.push_back({E, {E, caret, E}});
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  g.prods.push_back({E, {E, conj, E}});
  g.prods.push_back({E, {neg, E}});
  g.prods.push_back({E, {True}});
  g.prods.push_back({E, {False}});

  return g;
}

FirstFollow computeFirstFollow(const Grammar& g) {
  FirstFollow ff;
  int T = (int)g.termNames.size();
  int NT = (int)g.nonTermNames.size();
  int start = g.startNonTerm;

  for (int i = 0; i < NT; ++i) ff.first[T+i] = {};
  for (int i = 0; i < NT; ++i) ff.follow[T+i] = {};
  ff.follow[start - 2] = ff.follow[start - 2];
  ff.follow[start] = ff.follow[start];

  ff.follow[T+0].insert(T-1); 

  bool changed = true;
  while (changed) {
    changed = false;
    for (auto& p : g.prods) {
      int A = p.left;
      for (size_t i = 0; i < p.right.size(); ++i) {
        int X = p.right[i];
        if (isNonTerminal(X, T)) {
          if (i + 1 < p.right.size()) {
            int Y = p.right[i+1];
            if (isTerminal(Y, T)) {
              if (ff.follow[X].insert(Y).second) changed = true;
            } else {
              for (int a : ff.first[Y]) if (ff.follow[X].insert(a).second) changed = true;
            }
          } else {
            for (int b : ff.follow[A]) if (ff.follow[X].insert(b).second) changed = true;
          }
        }
      }
      int firstAdd = -1;
      for (int sym : p.right) {
        if (isTerminal(sym, T)) { firstAdd = sym; break; }
        for (int a : ff.first[sym]) if (ff.first[p.left].insert(a).second) changed = true;
        break;
      }
      if (firstAdd != -1) if (ff.first[p.left].insert(firstAdd).second) changed = true;
    }
  }
  return ff;
}

static std::vector<Item> closure(const Grammar& g, const std::vector<Item>& I) {
  int T = (int)g.termNames.size();
  std::vector<Item> res = I;
  bool changed = true;
  while (changed) {
    changed = false;
    for (size_t idx = 0; idx < res.size(); ++idx) {
      auto it = res[idx];
      const auto& prod = g.prods[it.prodId];
      if (it.dot < (int)prod.right.size()) {
        int X = prod.right[it.dot];
        if (isNonTerminal(X, T)) {
          for (size_t j = 0; j < g.prods.size(); ++j) {
            if (g.prods[j].left == X) {
              Item ni{(int)j, 0};
              auto found = std::find_if(res.begin(), res.end(), [&](const Item& k){return k.prodId==ni.prodId && k.dot==ni.dot;});
              if (found == res.end()) { res.push_back(ni); changed = true; }
            }
          }
        }
      }
    }
  }
  return res;
}

static std::vector<Item> goTo(const Grammar& g, const std::vector<Item>& I, int X) {
  std::vector<Item> J;
  for (auto it : I) {
    const auto& p = g.prods[it.prodId];
    if (it.dot < (int)p.right.size() && p.right[it.dot] == X) {
      J.push_back({it.prodId, it.dot + 1});
    }
  }
  return closure(g, J);
}

std::vector<State> buildLR0(const Grammar& g, std::unordered_map<int, std::unordered_map<int,int>>& go) {
  int T = (int)g.termNames.size();
  std::vector<State> C;
  std::vector<Item> I0 = closure(g, { Item{0,0} });
  C.push_back(State{I0});

  bool changed = true;
  while (changed) {
    changed = false;
    size_t currentSize = C.size();
    for (size_t i = 0; i < currentSize; ++i) {
      std::unordered_set<int> symbols;
      for (auto it : C[i].items) {
        const auto& p = g.prods[it.prodId];
        if (it.dot < (int)p.right.size()) symbols.insert(p.right[it.dot]);
      }
      for (int X : symbols) {
        auto J = goTo(g, C[i].items, X);
        if (J.empty()) continue;
        int existing = -1;
        for (size_t k = 0; k < C.size(); ++k) {
          if (C[k].items.size() == J.size()) {
            bool same = true;
            for (size_t m = 0; m < J.size(); ++m) {
              if (C[k].items[m].prodId != J[m].prodId || C[k].items[m].dot != J[m].dot) { same = false; break; }
            }
            if (same) { existing = (int)k; break; }
          }
        }
        if (existing == -1) {
          existing = (int)C.size();
          C.push_back(State{J});
          changed = true;
        }
        go[(int)i][X] = existing;
      }
    }
  }
  return C;
}
