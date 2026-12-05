#include <aoc/io.h>

#include <iostream>
#include <unordered_map>

using namespace std;

const unordered_map<char, int> kColors{
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};

int main(int argc, char* argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  string program((istreambuf_iterator<char>(inf)), istreambuf_iterator<char>());
  // often there is a newline at the end of the file
  if (!program.empty() && program.back() == '\n') {
    program.pop_back();
  }

  int distance{0};
  int pos{0};
  for (const char c : program) {
    int npos{kColors.at(c)};
    if (pos == npos) {
      distance += kColors.size();
    } else {
      distance += (npos - pos + kColors.size()) % kColors.size();
    }

    pos = npos;
  }

  cout << "Answer: " << distance << endl;
  return 0;
}
