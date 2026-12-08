#include <aoc/io.h>

#include <array>
#include <cmath>
#include <iostream>
#include <ranges>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;
using Graph = unordered_map<int, unordered_set<int>>;

Graph createGraph(const vector<string> &lines) {
  Graph graph;

  for (const auto &line : lines) {
    auto sepPos{line.find('-')};
    int from{stoi(line.substr(0, sepPos))};
    vector<int> to{aoc::getListInt(line.substr(sepPos + 1), ",")};

    for (const int t : to) {
      graph[from].insert(t);
      graph[t].insert(from);
    }
  }

  return graph;
}

array<int, 4> getStart(const Graph &graph) {
  auto corners = graph | views::filter([](const auto &pair) {
                   return pair.second.size() < 3;
                 });

  int pos = corners.begin()->first;
  unordered_set<int> visited;

  const auto area{graph.size()};
  const int sideLen{static_cast<int>(sqrt(area))};

  int numFound{0};
  int distance{0};
  array<int, 4> starts;
  while (numFound < 4) {
    visited.insert(pos);

    for (const int nbr : graph.at(pos)) {
      if (visited.contains(nbr))
        continue;
      if (graph.at(nbr).size() > 3)
        continue;

      // it is an edge or corner
      pos = nbr;
      break;
    }

    ++distance;
    if (distance == sideLen / 2) {
      ++numFound;
      starts[0] = pos;
    } else if (distance == (3 * sideLen / 2) - 1) {
      ++numFound;
      starts[1] = pos;
    } else if (distance == (5 * sideLen / 2) - 2) {
      ++numFound;
      starts[2] = pos;
    } else if (distance == (7 * sideLen / 2) - 3) {
      ++numFound;
      starts[3] = pos;
    }
  }

  return starts;
}

// bfs internal (four-connected) nodes
unordered_set<int> bfs(const Graph &graph, int start) {
  const auto area{graph.size()};
  const int sideLen{static_cast<int>(sqrt(area))};

  unordered_set<int> visited, neighbours;
  neighbours.insert(start);
  int distance{0};
  while (distance++ < sideLen / 2) {
    unordered_set<int> nextNeighbours;

    for (const int nbr : neighbours) {
      visited.insert(nbr);
      for (const int n : graph.at(nbr)) {
        if (visited.contains(n) || graph.at(n).size() < 4)
          continue;
        nextNeighbours.insert(n);
      }
    }

    neighbours = nextNeighbours;
  }

  return neighbours;
}

int getMiddle(const unordered_set<int> &c1, const unordered_set<int> &c2,
              const unordered_set<int> &c3, const unordered_set<int> &c4) {
  for (const int c : c1) {
    if (c2.contains(c) && c3.contains(c) && c4.contains(c))
      return c;
  }

  throw runtime_error("Candidates contain no overlaps");
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};
  Graph graph{createGraph(lines)};

  array<int, 4> starts{getStart(graph)};
  auto c1{bfs(graph, starts[0])};
  auto c2{bfs(graph, starts[1])};
  auto c3{bfs(graph, starts[2])};
  auto c4{bfs(graph, starts[3])};

  cout << "Answer: " << getMiddle(c1, c2, c3, c4) << endl;
  return 0;
}
