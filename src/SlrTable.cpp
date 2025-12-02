#include "SlrTable.h"
#include "Grammar.h"
#include <sstream>

static bool isTerminal(int sym, int tcount) { return sym >= 0 && sym < tcount; }
static bool isNonTerminal(int sym, int tcount) { return sym >= tcount; }

SlrTable buildSlrTable(const Grammar& g) {
  SlrTable t;
  t.termNames = g.termNames;
  t.nonTermNames = g.nonTermNames;
  t.prods = g.prods;

  auto ff = computeFirstFollow(g);
  t.follow = ff.follow;

  std::unordered_map<int, std::unordered_map<int,int>> go;
  t.states = buildLR0(g, go);
  t.go = go;

  int T = (int)g.termNames.size();
  for (int i = 0; i < (int)t.states.size(); ++i) {
    for (auto it : t.states[i].items) {
      const auto& p = g.prods[it.prodId];
      if (it.dot < (int)p.right.size()) {
        int X = p.right[it.dot];
        if (isTerminal(X, T)) {
          int s = t.go[i][X];
          auto& cell = t.action[i][X];
          if (cell.kind != ActionKind::Error && !(cell.kind==ActionKind::Shift && cell.target==s)) {
            std::ostringstream oss; oss << "conflict at state "<<i<<" on '"<<g.termNames[X]<<"'";
            t.actionConflicts.push_back(oss.str());
          }
          cell.kind = ActionKind::Shift; cell.target = s;
        }
      } else {
        if (p.left == g.startNonTerm) {
          auto& cell = t.action[i][T-1];
          cell.kind = ActionKind::Accept; cell.target = -1;
        } else {
          for (int a : t.follow[p.left]) {
            auto& cell = t.action[i][a];
            if (cell.kind == ActionKind::Shift) continue;
            if (cell.kind != ActionKind::Error && cell.target != it.prodId) {
              std::ostringstream oss; oss << "conflict at state "<<i<<" on '"<<g.termNames[a]<<"'";
              t.actionConflicts.push_back(oss.str());
            }
            cell.kind = ActionKind::Reduce; cell.target = it.prodId;
          }
        }
      }
    }
  }
  return t;
}
