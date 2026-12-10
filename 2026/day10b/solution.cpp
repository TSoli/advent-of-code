#include <aoc/graph.h>
#include <aoc/io.h>

#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;
using Graph = vector<string>;
using Positions = unordered_set<aoc::Position, aoc::PositionHash>;
using PathEnds = array<aoc::Position, 2>;
using DistMap = vector<vector<int>>;

static inline size_t mix(size_t x) {
  x += 0x9e3779b97f4a7c15ULL;
  x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
  x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
  return x ^ (x >> 31);
}

struct PositionsHash {
  size_t operator()(const Positions& positions) const noexcept {
    size_t seed{0};

    for (const auto& p : positions) {
      seed += mix(aoc::PositionHash{}(p));
    }

    return seed;
  }
};

struct State {
  Positions positions;
  int steps;
  int score;

  bool operator>(const State& other) const { return score > other.score; }
};

vector<Graph> getGraphs(const vector<string>& lines) {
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

DistMap distancesFrom(const Graph& graph, const Positions& targets) {
  DistMap dist(graph.size(), vector<int>(graph[0].size(), -1));
  queue<aoc::Position> q;
  for (const auto& t : targets) {
    dist[t.i][t.j] = 0;
    q.push(t);
  }

  while (!q.empty()) {
    auto pos{q.front()};
    q.pop();
    for (const auto& dir : aoc::kDirections4) {
      auto next{pos + dir};
      if (graph[next.i][next.j] == '#' || dist[next.i][next.j] != -1) continue;
      dist[next.i][next.j] = dist[pos.i][pos.j] + 1;
      q.push(next);
    }
  }

  return dist;
}

int getMaxDistance(const Positions& robotPositions, const DistMap& dist) {
  int maxDistance{0};
  for (const auto& pos : robotPositions) {
    maxDistance = max(maxDistance, dist[pos.i][pos.j]);
  }

  return maxDistance;
}

State updateState(const auto& graph, const State& state, const DistMap& dist,
                  const aoc::Direction dir) {
  auto prevPositions{state.positions};
  Positions nextPositions;
  while (!prevPositions.empty()) {
    vector<aoc::Position> currPositions{*prevPositions.begin()};
    prevPositions.erase(currPositions.back());
    while (prevPositions.contains(currPositions.back() + dir)) {
      prevPositions.erase(currPositions.back() + dir);
      currPositions.push_back(currPositions.back() + dir);
    }

    auto nextPos{currPositions.back() + dir};
    auto hitCrystal{graph[nextPos.i][nextPos.j] == '#'};
    auto hitRobot{nextPositions.contains(nextPos)};
    auto addDir{hitCrystal || hitRobot ? aoc::Direction({0, 0}) : dir};
    for (const auto& pos : currPositions) {
      nextPositions.insert(pos + addDir);
    }
  }

  auto score{getMaxDistance(nextPositions, dist) + state.steps + 1};
  return {nextPositions, state.steps + 1, score};
}

int aStar(const Graph& graph, const Positions& robotPositions,
          const Positions& targets) {
  const auto dist{distancesFrom(graph, targets)};
  unordered_set<Positions, PositionsHash> visited;

  priority_queue<State, vector<State>, greater<>> pq;
  pq.push({robotPositions, 0, getMaxDistance(robotPositions, dist)});

  while (!pq.empty()) {
    auto currState{pq.top()};
    pq.pop();
    if (currState.positions == targets) return currState.steps;
    if (!visited.insert(currState.positions).second) continue;
    for (const auto& dir : aoc::kDirections4) {
      pq.push(updateState(graph, currState, dist, dir));
    }
  }

  return -1;
}

Positions getPositions(const auto& graph, const char target) {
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

int getNumInstructions(const Graph& graph) {
  Positions shelterPositions{getPositions(graph, 'S')};
  Positions robotPositions{getPositions(graph, '@')};
  return aStar(graph, robotPositions, shelterPositions);
}

int main(int argc, char* argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};
  vector<Graph> graphs{getGraphs(lines)};

  long long total{1};
  for (const auto& graph : graphs) {
    auto num{getNumInstructions(graph)};
    cout << num << "\n";
    total *= num;
  }

  cout << "Answer: " << total << endl;
  return 0;
}
