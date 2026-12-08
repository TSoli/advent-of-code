#include <aoc/io.h>

#include <array>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

const string kTarget{"SHOVEL"};

unordered_map<string, vector<string>>
getInstructions(const vector<string> &lines) {
  unordered_map<string, vector<string>> instructions;
  for (const auto &line : lines) {
    vector<string> parts{aoc::getListString(line, " ")};
    auto item{parts[0]};
    vector<string> rest(parts.begin() + 1, parts.end());
    instructions[item] = rest;
  }

  return instructions;
}

array<int, 2>
getItemLocation(const unordered_map<string, vector<string>> &instructions,
                const string &item) {
  auto instruction{instructions.at(item)};
  if (instruction[1] == "at") {
    auto location{aoc::getListString(instruction[2], ",")};
    return {stoi(location[0]), stoi(location[1])};
  }

  if (instruction[1] == "between") {
    auto i1{getItemLocation(instructions, instruction[2])};
    auto i2{getItemLocation(instructions, instruction[4])};
    return {(i1[0] + i2[0]) / 2, (i1[1] + i2[1]) / 2};
  }

  // offset
  auto base{getItemLocation(instructions, instruction.back())};
  auto offset{aoc::getListString(instruction[1], ",")};

  return {base[0] + stoi(offset[0]), base[1] + stoi(offset[1])};
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};
  auto instructions{getInstructions(lines)};
  auto location{getItemLocation(instructions, kTarget)};

  cout << "Answer: " << location[0] << "," << location[1] << endl;
  return 0;
}
