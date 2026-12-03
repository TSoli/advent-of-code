#include <aoc/io.h>

#include <iostream>
#include <vector>

using namespace std;
using Forest = vector<string>;

int countSquares(Forest& forest, size_t i, size_t j) {
  if (forest[i][j] != '#') return 0;

  int numSquares{0};
  size_t ii{i};
  size_t jj{j};

  for (++ii, ++jj; ii < forest.size() && jj < forest[ii].length(); ++ii, ++jj) {
    numSquares += (forest[ii][jj] == '#') && (forest[i][jj] == '#') &&
                  (forest[ii][j] == '#');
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
