#include <aoc/io.h>

#include <iostream>
#include <string>
#include <vector>

using ll = long long;

const ll kInit{2026};

bool checkCondition(ll value, const vector<string> &instruction) {
  string op{instruction[7]};
  ll operand{stoll(instruction[8])};
  return (op == "<" && value < operand) || (op == ">" && value > operand);
}

ll processInstructions(const vector<string> &instructions, ll value) {
  for (const auto instruction : instructions) {
    auto parts{aoc::getListString(instruction, " ")};
    bool condition{true};
    if (parts.size() > 5) {
      condition = checkCondition(value, parts);
    }

    if (!condition)
      continue;

    auto op{parts[3]};
    if (op == "+") {
      value += stoll(parts[4]);
    } else {
      // op == -
      value = stoll(parts[2]) - value;
    }
  }
  return value;
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};

  cout << "Answer: " << processInstructions(lines, kInit) << endl;
  return 0;
}
