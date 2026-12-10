#include <aoc/graph.h>
#include <aoc/io.h>

#include <iostream>
#include <map>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;
using Graph = vector<string>;
using Positions = unordered_set<aoc::Position, aoc::PositionHash>;
using PathEnds = array<aoc::Position, 2>;

vector<Graph> getGraphs(const vector<string> &lines) {
  vector<Graph> graphs;
  int i{0};
  while (i < lines.size()) {
    Graph currGraph;
    while (i < lines.size() && !lines[i].empty()) {
      currGraph.push_back(lines[i++]);
    }
    graphs.push_back(currGraph);
    ++i;
  }
  return graphs;
}

void bfs(const Graph &graph, const aoc::Position start, const char target,
         map<int, vector<PathEnds>> &paths) {
  int len{0};
  Positions frontier{start};
  Positions visited{start};

  while (!frontier.empty()) {
    ++len;
    Positions nextFrontier;
    for (const auto &pos : frontier) {
      for (const auto &dir : aoc::kDirections4) {
        aoc::Position nPos{pos + dir};
        const auto tile{graph[nPos.i][nPos.j]};
        if (tile == '#' || visited.contains(nPos))
          continue;

        if (tile == target)
          paths[len].push_back({start, nPos});

        visited.insert(nPos);
        nextFrontier.insert(nPos);
      }
    }

    frontier = nextFrontier;
  }
}

Positions getPositions(const auto &graph, const char target) {
  Positions positions;
  for (int i{0}; i < graph.size(); ++i) {
    for (int j{0}; j < graph[i].size(); ++j) {
      if (graph[i][j] == target) {
        positions.insert({i, j});
      }
    }
  }

  return positions;
}

int getNumInstructions(const Graph &graph) {
  Positions shelterPositions{getPositions(graph, 'S')};
  Positions robotPositions{getPositions(graph, '@')};

  map<int, vector<PathEnds>> paths;
  for (const auto &pos : shelterPositions) {
    bfs(graph, pos, '@', paths);
  }

  int total{0};
  for (const auto &[len, ends] : paths) {
    for (const auto &es : ends) {
      if (shelterPositions.contains(es[0]) && robotPositions.contains(es[1])) {
        total += len;
        shelterPositions.erase(es[0]);
        robotPositions.erase(es[1]);

        if (shelterPositions.empty())
          break;
      }
    }
  }

  return total;
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};
  vector<Graph> graphs{getGraphs(lines)};

  long long total{1};
  for (const auto &graph : graphs) {
    total *= getNumInstructions(graph);
  }

  cout << "Answer: " << total << endl;
  return 0;
}
