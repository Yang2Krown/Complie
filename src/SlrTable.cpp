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
<<<<<<< HEAD
  // 优先级映射：prec 越大表示优先级越低，便于比较（也可以相反，这里使用越小越高）
  // 采用：1(最高) 一元 ! 和 一元-；2 */；3 +-；4 关系；5 ^（与）；7 v
  auto setOp = [&](int termIdx, int prec, bool right){ t.opInfo[termIdx] = OpInfo{prec, right}; };
  setOp(20, 1, true);  // ¬
=======
<<<<<<< HEAD
  // 优先级映射：prec 越大表示优先级越低，便于比较（也可以相反，这里使用越小越高）
  // 采用：1(最高) 一元 ! 和 一元-；2 */；3 +-；4 关系；5 ^（与）；7 v
  auto setOp = [&](int termIdx, int prec, bool right){ t.opInfo[termIdx] = OpInfo{prec, right}; };
  setOp(20, 1, true);  // !
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  setOp(10, 1, true);  // 一元 - （特殊处理按产生式识别）
  setOp(11, 2, false); // *
  setOp(12, 2, false); // /
  setOp(9, 3, false);  // +
  setOp(10, 3, false); // - 二元
  setOp(17, 4, false); // 关系运算符集合
<<<<<<< HEAD
  setOp(19, 5, false); // ∧ 作为与
=======
  setOp(19, 5, false); // ^ 作为与
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  setOp(18, 7, false); // v

  // 为产生式设置优先级（取右端最右终结符）
  t.prodPrec.resize(t.prods.size(), 0);
  for (size_t pid = 0; pid < t.prods.size(); ++pid) {
    const auto& p = t.prods[pid];
    int prec = 0;
    // 特判一元 - 和 !
    if (p.right.size() == 2 && p.right[0] == 10) prec = 1; // E -> - E
    else if (p.right.size() == 2 && p.right[0] == 20) prec = 1; // E -> ! E
    else {
      for (int k = (int)p.right.size() - 1; k >= 0; --k) {
        int sym = p.right[k];
        auto it = t.opInfo.find(sym);
        if (it != t.opInfo.end()) { prec = it->second.prec; break; }
      }
    }
    t.prodPrec[pid] = prec; // 0 表示无优先级（如括号、id、num）
  }

  // 构造移进集合与归约候选，便于冲突消解
  std::unordered_map<int, std::unordered_map<int, int>> shiftTo;
  std::unordered_map<int, std::unordered_map<int, int>> reduceTo;
<<<<<<< HEAD
=======
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  for (int i = 0; i < (int)t.states.size(); ++i) {
    for (auto it : t.states[i].items) {
      const auto& p = g.prods[it.prodId];
      if (it.dot < (int)p.right.size()) {
        int X = p.right[it.dot];
        if (isTerminal(X, T)) {
          int s = t.go[i][X];
<<<<<<< HEAD
=======
<<<<<<< HEAD
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
          shiftTo[i][X] = s;
        }
      } else {
        if (p.left == g.startNonTerm) {
          t.action[i][T-1] = Action{ActionKind::Accept, -1};
        } else {
          for (int a : t.follow[p.left]) {
            reduceTo[i][a] = it.prodId;
<<<<<<< HEAD
=======
=======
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
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
          }
        }
      }
    }
  }
<<<<<<< HEAD
=======
<<<<<<< HEAD
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8

  auto hasShift = [&](int st, int a){ return shiftTo[st].count(a) > 0; };
  auto hasReduce = [&](int st, int a){ return reduceTo[st].count(a) > 0; };
  auto chooseByPrec = [&](int st, int a){
    int rprod = reduceTo[st][a];
    int rprec = t.prodPrec[rprod];
    auto oit = t.opInfo.find(a);
    int aprec = (oit==t.opInfo.end()?0:oit->second.prec);
    if (rprec == 0 && aprec == 0) return ActionKind::Reduce; // 无优先级，默认归约
    if (aprec == 0) return ActionKind::Reduce;
    if (rprec == 0) return ActionKind::Shift;
    if (aprec < rprec) return ActionKind::Shift; // 来符优先级更高 → 移进
    if (aprec > rprec) return ActionKind::Reduce; // 更低 → 归约
    bool right = oit->second.rightAssoc;
    return right ? ActionKind::Shift : ActionKind::Reduce;
  };

  // 应用策略：dangling else，分号/# 强制归约，通用优先级
  for (int i = 0; i < (int)t.states.size(); ++i) {
    for (int a = 0; a < T; ++a) {
      bool sft = hasShift(i, a);
      bool red = hasReduce(i, a);
      if (!sft && !red) continue;
      Action final;
      if (sft && red) {
        bool decided = false;
        // else 优先移进
        if (t.termNames[a] == "else") { final = Action{ActionKind::Shift, shiftTo[i][a]}; decided = true; }
        // 分号或输入结束优先归约
        if (!decided && (t.termNames[a] == ";" || t.termNames[a] == "#")) { final = Action{ActionKind::Reduce, reduceTo[i][a]}; decided = true; }
        // 一般优先级
        if (!decided) {
          auto kind = chooseByPrec(i, a);
          final = (kind == ActionKind::Shift) ? Action{ActionKind::Shift, shiftTo[i][a]} : Action{ActionKind::Reduce, reduceTo[i][a]};
        }
        t.resolvedConflictCount++;
      } else if (sft) {
        final = Action{ActionKind::Shift, shiftTo[i][a]};
      } else {
        final = Action{ActionKind::Reduce, reduceTo[i][a]};
      }
      t.action[i][a] = final;
    }
  }
<<<<<<< HEAD
=======
=======
>>>>>>> 71c45cb1e479641748d30dfec7470fc5d81d4cf2
>>>>>>> 42c73af6cdcb85e5367d4e4c5250b55372f76ec8
  return t;
}
