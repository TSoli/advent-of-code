#include <aoc/graph.h>
#include <aoc/io.h>

#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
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

unordered_map<aoc::Direction, char, aoc::DirectionHash>
getConnections(const Graph &graph, const aoc::Position &pos) {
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

  return connections;
}

int checkLoop(const Graph &graph, aoc::Position pos) {
  int len{0};
  auto startPos{pos};
  auto tile{graph[pos.i][pos.j]};
  auto dir{(tile == '-' || tile == 'F' || tile == 'L') ? aoc::kRight
           : (tile == 'J')                             ? aoc::kLeft
                                                       : aoc::kDown};
  do {
    if (!aoc::inBounds(graph, pos))
      return -1;

    auto tile{graph[pos.i][pos.j]};
    if (graph[pos.i][pos.j] == '.')
      return -1;

    if (tile == '7') {
      if (dir == aoc::kUp) {
        dir = aoc::kLeft;
      } else {
        dir = aoc::kDown;
      }
    } else if (tile == 'F') {
      if (dir == aoc::kUp) {
        dir = aoc::kRight;
      } else {
        dir = aoc::kDown;
      }
    } else if (tile == 'L') {
      if (dir == aoc::kDown) {
        dir = aoc::kRight;
      } else {
        dir = aoc::kUp;
      }
    } else if (tile == 'J') {
      if (dir == aoc::kDown) {
        dir = aoc::kLeft;
      } else {
        dir = aoc::kUp;
      }
    }
    pos += dir;
    ++len;
  } while (pos != startPos);

  return len;
}

bool fixTile(Graph &graph, const aoc::Position pos, const int circuitLen) {
  if (graph[pos.i][pos.j] != '.')
    return true;

  unordered_map<aoc::Direction, char, aoc::DirectionHash> connections{
      getConnections(graph, pos)};

  if (connections.size() < 2)
    runtime_error("Could not place initial tiles");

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
    return true;

  for (const auto &[c, dirs] : kDirectionMap) {
    if (forcedConnections.contains(dirs[0]) &&
        forcedConnections.contains(dirs[1])) {
      graph[pos.i][pos.j] = c;
    }
  }
  int loopSize{checkLoop(graph, pos)};
  if (loopSize != -1 && loopSize < circuitLen) {
    return false;
  }

  for (const auto &[dir, _] : connections) {
    if (!fixTile(graph, pos + dir, circuitLen)) {
      return false;
    };
  }

  return true;
}

void fillGraph(Graph &graph, const int circuitLen) {
  for (int i{0}; i < graph.size(); ++i) {
    for (int j{0}; j < graph[i].size(); ++j) {
      fixTile(graph, {i, j}, circuitLen);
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

vector<aoc::Position> getEmptyTiles(const Graph &graph) {
  vector<aoc::Position> emptyTiles;
  for (int i{0}; i < graph.size(); ++i) {
    for (int j{0}; j < graph[i].size(); ++j) {
      if (graph[i][j] == '.') {
        emptyTiles.push_back({i, j});
      }
    }
  }

  return emptyTiles;
}

vector<char> getPossibleTiles(const Graph &graph, const aoc::Position &pos) {
  vector<char> possiblities;
  auto connections{getConnections(graph, pos)};
  unordered_map<aoc::Direction, char, aoc::DirectionHash> forcedConnections;
  for (const auto [dir, c] : connections) {
    if (c != '.') {
      forcedConnections[dir] = c;
    }
  }

  for (const auto &[c, dirs] : kDirectionMap) {
    if ((connections.contains(dirs[0]) && connections.contains(dirs[1]))) {
      bool allMatched = true;
      for (const auto &[fd, fc] : forcedConnections)
        if (fd != dirs[0] && fd != dirs[1])
          allMatched = false;
      if (allMatched) {
        possiblities.push_back(c);
      }
    }
  }

  return possiblities;
}

bool tryPlaceTiles(Graph &graph, vector<aoc::Position> emptyTiles,
                   const int circuitLen) {
  if (emptyTiles.empty())
    return true;

  auto prevEmptyTiles{emptyTiles};
  auto prevGraph{graph};

  auto candidate{emptyTiles.back()};
  while (graph[candidate.i][candidate.j] != '.') {
    emptyTiles.pop_back();
    if (emptyTiles.empty())
      return true;
    candidate = emptyTiles.back();
  }

  auto possiblities{getPossibleTiles(graph, candidate)};
  if (possiblities.empty())
    return false;

  emptyTiles.pop_back();
  for (const char pos : possiblities) {
    graph[candidate.i][candidate.j] = pos;
    int loopSize{checkLoop(graph, candidate)};
    if (loopSize != -1 && loopSize < circuitLen) {
      graph = prevGraph;
      emptyTiles = prevEmptyTiles;
      continue;
    }

    bool success{true};
    auto connections{getConnections(graph, candidate)};
    for (const auto &[dir, c] : connections) {
      if (!fixTile(graph, candidate + dir, circuitLen)) {
        success = false;
        break;
      }
    }

    emptyTiles = getEmptyTiles(graph);

    if (!success || !tryPlaceTiles(graph, emptyTiles, circuitLen)) {
      graph = prevGraph;
      emptyTiles = prevEmptyTiles;
    } else {
      return true;
    }
  }

  return false;
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  Graph graph{aoc::readLines(inf)};

  int circuitLen{0};
  for (auto &row : graph)
    for (char c : row)
      if (c != '#')
        ++circuitLen;

  fillGraph(graph, circuitLen);

  auto emptyTiles{getEmptyTiles(graph)};
  if (!tryPlaceTiles(graph, emptyTiles, circuitLen)) {
    throw runtime_error("Could not complete the circuit\n");
  }

  for (const auto &row : graph) {
    cout << row << "\n";
  }

  cout << "Answer: " << getTime(graph) << endl;
  return 0;
}
