#include <aoc/io.h>

#include <iostream>
#include <vector>

using namespace std;
using Forest = vector<string>;

int countSquares(const Forest& forest, int i, int j) {
  if (forest[i][j] != '#') return 0;

  int numSquares{0};

  for (int ii = i; ii < forest.size(); ++ii) {
    for (int jj = j + 1; jj < forest[ii].length(); ++jj) {
      if (forest[ii][jj] != '#') continue;
      int di{ii - i};
      int dj{jj - j};
      int ki{ii + dj};
      int kj{jj - di};

      if (ki < 0 || kj < 0 || ki >= forest.size() ||
          kj >= forest[ki].length() || forest[ki][kj] != '#') {
        continue;
      }

      ki = i + dj;
      kj = j - di;

      if (ki < 0 || kj < 0 || ki >= forest.size() ||
          kj >= forest[ki].length() || forest[ki][kj] != '#') {
        continue;
      }

      ++numSquares;
    }
  }

  return numSquares;
}

int main(int argc, char* argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  Forest forest{aoc::readLines(inf)};

  int total{0};
  for (size_t i{0}; i < forest.size(); ++i) {
    for (size_t j{0}; j < forest[i].length(); ++j) {
      total += countSquares(forest, i, j);
    }
  }

  cout << "Answer: " << total << endl;
  return 0;
}
