#include <aoc/io.h>

#include <algorithm>
#include <iostream>
#include <unordered_map>

using namespace std;

const unordered_map<char, int> kColors{
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);

  string program((istreambuf_iterator<char>(inf)), istreambuf_iterator<char>());
  // often there is a newline at the end of the file
  if (!program.empty() && program.back() == '\n') {
    program.pop_back();
  }

  unordered_map<int, int> freqs;
  for (const auto c : program) {
    freqs[kColors.at(c)]++;
  }

  int distance{0};
  int pos{0};
  while (any_of(freqs.begin(), freqs.end(),
                [](const auto &pair) { return pair.second > 0; })) {
    distance += kColors.size() * freqs[pos];
    freqs[pos] = 0;
    for (int i{1}; i < kColors.size(); ++i) {
      if (freqs[(pos - i + kColors.size()) % kColors.size()]) {
        distance += kColors.size() - i;
        pos = (pos - i + kColors.size()) % kColors.size();
        freqs[pos]--;
        break;
      }
    }
  }

  cout << "Answer: " << distance << endl;
  return 0;
}
