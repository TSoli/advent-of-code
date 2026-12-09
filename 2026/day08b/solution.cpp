#include <aoc/io.h>

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

void getNOffset(const double i, long long &n, long long &o) {
  n = floor((-1 + sqrt(1 + 4 * 2 * i)) / 2);
  long long sn = n * (n + 1) / 2;
  o = i - sn;
}

char charAt(long long idx, const string &seed) {
  while (idx >= seed.size()) {
    long long n, o;
    long long offset{static_cast<long long>(idx - seed.size())};
    getNOffset(offset, n, o);
    idx = 2 * n - o;
  }
  return seed[idx];
}
string getPassword(const string &seed, const long long start,
                   const long long end) {
  string pass;
  for (long long idx{start}; idx < end; ++idx) {
    pass += charAt(idx, seed);
  }

  return pass;
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};

  const string seed{aoc::getListString(lines[0], " ")[1]};
  const long long start{stoi(aoc::getListString(lines[1], " ")[2]) +
                        100000000000000LL - 1};
  const int len{stoi(aoc::getListString(lines[2], " ")[2])};
  const long long end{start + len};

  cout << "Answer: " << getPassword(seed, start, end) << endl;
  return 0;
}
