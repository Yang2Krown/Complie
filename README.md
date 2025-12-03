# 编译原理课程设计：控制语句文法3-1 词法+语法分析

## 构建

- CMake：`cmake -S . -B build && cmake --build build`
- 或直接：`g++ -std=gnu++17 -O2 src/*.cpp -Iinclude -o compiler`

## 运行

- `compiler tests/valid1.txt`
- 可选：`--print-table` 输出状态数与冲突信息。

## 说明

- 词法：关键字、标识符、数字、关系运算符、算术与布尔运算符，支持 `&` 代替 `∧`、`!` 代替 `¬`。
- 语法：自动计算 FIRST/FOLLOW、LR(0) 项目集族与 SLR(1) 表，逐步输出解析动作与归约产生式。
- 输出：词法记号表、符号表、解析步骤、最终判定与错误提示。
