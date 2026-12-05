#include <aoc/io.h>

#include <iostream>
#include <numeric>

using namespace std;

int numInstructions(const string &code) {
  int num{1};
  while (num < code.length()) {
    string instruction{code.substr(0, num)};
    int i{0};

    bool isValid{true};
    while (i < code.length()) {
      int j{static_cast<int>(i % instruction.length())};
      if (code[i] == '?') {
        ++i;
        continue;
      }

      if (instruction[j] == '?')
        instruction[j] = code[i];

      if (instruction[j] != code[i]) {
        isValid = false;
        break;
      }
      ++i;
    }

    if (isValid)
      return num;

    ++num;
  }

  return num;
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> codes{aoc::readLines(inf)};
  string code;
  for (const auto &c : codes) {
    code += c;
  }

  cout << "Answer: " << numInstructions(code) << endl;
  return 0;
}
