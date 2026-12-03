#include <aoc/io.h>

#include <array>
#include <iostream>
#include <numeric>
#include <unordered_map>

using namespace std;

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  unordered_map<int, int> ids;

  int num;
  array<int, 3> bigIds;
  array<int, 3> freqs;
  while (inf >> num) {
    ++ids[num];
  }

  for (const auto &[k, v] : ids) {
    for (int i{0}; i < bigIds.size(); ++i) {
      if (v > freqs[i]) {
        for (auto j{bigIds.size() - 1}; j > i; --j) {
          bigIds[j] = bigIds[j - 1];
          freqs[j] = freqs[j - 1];
        }
        bigIds[i] = k;
        freqs[i] = v;
        break;
      }
    }
  }

  int product{reduce(bigIds.begin(), bigIds.end(), 1, multiplies<>())};
  cout << "Answer: " << product << endl;
  return 0;
}
