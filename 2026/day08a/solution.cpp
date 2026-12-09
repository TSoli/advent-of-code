#include <aoc/io.h>

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

string getPassword(string& seed, const int start, const int len, const int n) {
  if (seed.length() >= start + len - 1) {
    return seed.substr(start - 1, len);
  }

  string add{seed.substr(n - 1, n)};
  ranges::reverse(add);
  seed.append(add);
  return getPassword(seed, start, len, n + 1);
}

int main(int argc, char* argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};

  string seed{aoc::getListString(lines[0], " ")[1]};
  int start{stoi(aoc::getListString(lines[1], " ")[2])};
  int len{stoi(aoc::getListString(lines[2], " ")[2])};

  cout << "Answer: " << getPassword(seed, start, len, 1) << endl;
  return 0;
}
