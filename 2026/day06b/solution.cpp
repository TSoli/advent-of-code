#include <aoc/io.h>
#include <pthread.h>

#include <algorithm>
#include <array>
#include <iostream>
#include <ranges>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;
using Graph = unordered_map<int, unordered_set<int>>;

constexpr int kTarget{2026};
const unordered_map<int, const array<int, 2>> kCoords{
    {1, {47, 30}},
    {2, {29, 59}},
    {3, {56, 35}},
};

// constexpr int kTarget{7};
// const unordered_map<int, const array<int, 2>> kCoords{
//     {1, {11, 20}},
//     {2, {10, 22}},
//     {3, {12, 20}},
// };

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

vector<int> knownNeighbours(const Graph &graph,
                            const unordered_map<int, array<int, 2>> &coords,
                            int node) {
  vector<int> known;
  for (const int nbr : graph.at(node)) {
    if (coords.contains(nbr)) {
      known.push_back(nbr);
    }
  }

  return known;
}

// distance to node
array<int, 2> bfs(const Graph &graph, int start, int end) {
  unordered_map<int, array<int, 2>> coords;
  unordered_set<int> neighbours;
  coords[start] = {0, 0};

  for (const auto nbr : graph.at(start)) {
    neighbours.insert(nbr);
    if (coords.size() == 1) {
      // arbitrarily choose the first
      coords[nbr] = {0, 1};
    } else if (coords.size() == 2) {
      int total{0};
      for (const auto n : graph.at(nbr)) {
        if (coords.contains(n))
          continue;

        total += knownNeighbours(graph, coords, n).size();
      }

      if (total) {
        coords[nbr] = {1, 0};
      } else {
        coords[nbr] = {0, -1};
      }
    } else {
      vector<int> knownNbrs;
      for (const auto n : graph.at(nbr)) {
        if (coords.contains(n))
          continue;

        auto newNbrs{knownNeighbours(graph, coords, n)};
        knownNbrs.insert(knownNbrs.end(), newNbrs.begin(), newNbrs.end());
      }

      if (knownNbrs.size() == 2) {
        if (ranges::any_of(coords, [](const auto &kv) {
              return kv.second == array<int, 2>({1, 0});
            })) {
          coords[nbr] = {-1, 0};
        } else {
          coords[nbr] = {1, 0};
        }
      } else {
        // only one known nbr which we are perpendicular to
        auto perp{coords.at(knownNbrs[0])};
        for (int &x : perp) {
          x = x ? 0 : -1;
        }
        coords[nbr] = perp;
      }
    }
  }

  while (coords.size()) {
    unordered_set<int> nextNeighbours;

    for (const auto &nbr : neighbours) {
      for (const int n : graph.at(nbr)) {
        if (coords.contains(n) || neighbours.contains(n))
          continue;

        auto knownNbrs{knownNeighbours(graph, coords, n)};

        if (knownNbrs.size() == 1) {
          // corner
          auto knownNodeCoords{coords.at(knownNbrs[0])};
          // add the sign so (1, 0) becomes (2, 0) or (0, -2) becomes (0, -3)
          for (auto &x : knownNodeCoords) {
            x += (x > 0) - (x < 0);
          }

          coords[n] = knownNodeCoords;
        } else {
          array<int, 2> newCoord;
          auto a{coords[knownNbrs[0]]};
          auto b{coords[knownNbrs[1]]};
          for (int i{0}; i < 2; ++i) {
            newCoord[i] = abs(a[i]) > abs(b[i]) ? a[i] : b[i];
          }
          coords[n] = newCoord;
        }

        if (n == end)
          return coords[n];

        nextNeighbours.insert(n);
      }
    }

    neighbours = nextNeighbours;
  }

  return {0, 0};
}

vector<array<int, 2>> getCandidates(const array<int, 2> &coords,
                                    const array<int, 2> &distance) {
  return {
      {coords[0] + distance[0], coords[1] + distance[1]},
      {coords[0] - distance[0], coords[1] + distance[1]},
      {coords[0] + distance[0], coords[1] - distance[1]},
      {coords[0] - distance[0], coords[1] - distance[1]},
  };
}

array<int, 2> triangulate(const unordered_map<int, const array<int, 2>> &coords,
                          const unordered_map<int, array<int, 2>> &distances) {
  vector<vector<array<int, 2>>> candidates;
  for (const auto &[k, v] : coords) {
    candidates.push_back(getCandidates(v, distances.at(k)));
  }

  for (const auto &c : candidates[0]) {
    bool found = std::ranges::all_of(
        candidates | views::drop(1), [&c](const auto &other) {
          return std::ranges::find(other, c) != other.end();
        });

    if (found) {
      return c;
    }
  }

  throw runtime_error("No candidate could be found");
}

int main(int argc, char *argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};
  Graph graph{createGraph(lines)};

  unordered_map<int, array<int, 2>> distances;
  for (const auto &[k, v] : kCoords) {
    distances[k] = bfs(graph, k, kTarget);
  }

  auto res{triangulate(kCoords, distances)};
  cout << "Answer: " << res[0] << "," << res[1] << endl;
  return 0;
}
