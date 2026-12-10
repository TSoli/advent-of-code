#include <aoc/graph.h>
#include <aoc/io.h>

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;
using Graph = vector<string>;
using ll = long long;

const unordered_map<char, array<aoc::Direction, 2>> kDirectionMap{
    {'|', {aoc::kUp, aoc::kDown}},   {'J', {aoc::kUp, aoc::kLeft}},
    {'L', {aoc::kUp, aoc::kRight}},  {'-', {aoc::kLeft, aoc::kRight}},
    {'7', {aoc::kLeft, aoc::kDown}}, {'F', {aoc::kRight, aoc::kDown}},
};

const unordered_map<char, int> kTimes{
    {'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13},
};

void fixTile(Graph &graph, const aoc::Position pos) {
  if (graph[pos.i][pos.j] != '.')
    return;

  unordered_map<aoc::Direction, char, aoc::DirectionHash> connections;

  for (const auto &dir : aoc::kDirections4) {
    aoc::Position testPos{pos + dir};
    if (!aoc::inBounds(graph, testPos)) {
      continue;
    }

    char tile{graph[testPos.i][testPos.j]};
    if (tile == '#')
      continue;

    bool canConnectUp{dir == aoc::kUp &&
                      (tile == '|' || tile == '7' || tile == 'F')};
    bool canConnectDown{dir == aoc::kDown &&
                        (tile == '|' || tile == 'J' || tile == 'L')};
    bool canConnectLeft{dir == aoc::kLeft &&
                        (tile == '-' || tile == 'F' || tile == 'L')};
    bool canConnectRight{dir == aoc::kRight &&
                         (tile == '-' || tile == '7' || tile == 'J')};
    bool canConnect{canConnectUp || canConnectDown || canConnectLeft ||
                    canConnectRight || tile == '.'};
    if (canConnect) {
      connections[dir] = tile;
    }
  }

  if (connections.size() < 2)
    return;

  unordered_map<aoc::Direction, char, aoc::DirectionHash> forcedConnections;
  if (connections.size() == 2) {
    forcedConnections = connections;
  } else {
    for (const auto &[dir, t] : connections) {
      if (t != '.') {
        forcedConnections[dir] = t;
      }
    }
  }

  if (forcedConnections.size() != 2)
    return;

  for (const auto &[c, dirs] : kDirectionMap) {
    if (forcedConnections.contains(dirs[0]) &&
        forcedConnections.contains(dirs[1])) {
      graph[pos.i][pos.j] = c;
    }
  }

  for (const auto &[dir, _] : connections) {
    fixTile(graph, pos + dir);
  }
}

void fillGraph(Graph &graph) {
  for (int i{0}; i < graph.size(); ++i) {
    for (int j{0}; j < graph[i].size(); ++j) {
      fixTile(graph, {i, j});
    }
  }
}

ll getTime(const Graph &graph) {
  ll time{0};
  for (int i{0}; i < graph.size(); ++i) {
    for (int j{0}; j < graph[i].size(); ++j) {
      char tile{graph[i][j]};
      if (!kTimes.contains(tile))
        continue;

      const int factor{1 + i + 1000 * j};
      time += factor * kTimes.at(tile);
    }
  }

  return time;
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  Graph graph{aoc::readLines(inf)};
  fillGraph(graph);

  for (const auto &row : graph) {
    cout << row << "\n";
  }

  cout << "Answer: " << getTime(graph) << endl;
  return 0;
}
