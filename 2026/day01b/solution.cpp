#include <aoc/io.h>

#include <array>
#include <iostream>
#include <limits>
#include <numeric>
#include <unordered_map>

using namespace std;

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  unordered_map<int, int> ids;

  int num;
  array<int, 3> smallIds;
  array<int, 3> freqs;
  freqs.fill(numeric_limits<int>::max());
  while (inf >> num) {
    ++ids[num];
  }

  for (const auto &[k, v] : ids) {
    for (int i{0}; i < smallIds.size(); ++i) {
      if (v < freqs[i]) {
        for (auto j{smallIds.size() - 1}; j > i; --j) {
          smallIds[j] = smallIds[j - 1];
          freqs[j] = freqs[j - 1];
        }
        smallIds[i] = k;
        freqs[i] = v;
        break;
      }
    }
  }

  int product{reduce(smallIds.begin(), smallIds.end(), 1, multiplies<>())};
  cout << "Answer: " << product << endl;
  return 0;
}
