#include <aoc/io.h>

#include <Eigen/Dense>
#include <array>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;
using Instruction = unordered_map<string, vector<vector<string>>>;
using Eigen::MatrixXd;
using Eigen::VectorXd;

const string kTarget{"X"};

unordered_map<string, Instruction>
getInstructions(const vector<string> &lines,
                unordered_map<string, int> &items) {
  unordered_map<string, Instruction> instructions;
  int id{0};
  for (const auto &line : lines) {
    vector<string> parts{aoc::getListString(line, " ")};
    auto item{parts[0]};

    if (!items.contains(item)) {
      items[item] = id++;
    }

    if (parts[2] == "at") {
      instructions[item]["at"].push_back({parts[3]});
    } else if (parts[2] == "between") {
      auto side1{parts[3]};
      auto side2{parts[5]};
      instructions[item]["between"].push_back({side1, side2});
      if (!items.contains(side1)) {
        items[side1] = id++;
      }
      if (!items.contains(side2)) {
        items[side2] = id++;
      }
    } else {
      // offset case
      auto base{parts.back()};
      instructions[item]["offset"].push_back({base, parts[2]});
      if (!items.contains(base)) {
        items[base] = id++;
      }
    }
  }

  return instructions;
}

int getItemLocation(const unordered_map<string, Instruction> &instructions,
                    const unordered_map<string, int> &items, int idx,
                    const string &item) {
  int numInstructions{0};
  for (const auto &[node, instr] : instructions) {
    for (const auto &[t, i] : instr) {
      numInstructions += i.size();
    }
  }
  int numUnknowns{static_cast<int>(items.size())};

  // x, y for each
  MatrixXd A{MatrixXd::Zero(numInstructions, numUnknowns)};
  MatrixXd B{VectorXd::Zero(numInstructions)};

  // populate matrices
  int i{0};
  for (const auto &[node, instrs] : instructions) {
    int j{items.at(node)};
    for (const auto &[t, operands] : instrs) {
      if (t == "at") {
        auto coords{aoc::getListInt(operands[0][0], ",")};
        A(i, j) = 1;
        B(i) = coords[idx];
        ++i;
      } else if (t == "offset") {
        for (const auto &ops : operands) {
          int k{items.at(ops[0])};
          auto coords{aoc::getListInt(ops[1], ",")};
          A(i, j) = 1;
          A(i, k) = -1;
          B(i) = coords[idx];
          ++i;
        }
      } else {
        // between
        for (const auto &ops : operands) {
          int k{items.at(ops[0])};
          int h{items.at(ops[1])};
          A(i, j) = 2;
          A(i, k) = -1;
          A(i, h) = -1;
          ++i;
        }
      }
    }
  }

  VectorXd x{A.completeOrthogonalDecomposition().solve(B)};
  i = items.at(item);
  return static_cast<int>(round(x(i)));
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};
  unordered_map<string, int> items;
  auto instructions{getInstructions(lines, items)};
  int x{getItemLocation(instructions, items, 0, kTarget)};
  int y{getItemLocation(instructions, items, 1, kTarget)};

  cout << "Answer: " << x << "," << y << endl;
  return 0;
}
