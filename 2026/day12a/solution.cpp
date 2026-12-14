#include <aoc/graph.h>
#include <aoc/io.h>

#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using ll = long long;
using Graph = vector<string>;
using GraphMap = unordered_map<char, Graph>;

// Order must match aoc::kDirections4 (up, right, down, left) since the
// dijkstra indexes both by the same loop variable.
enum class Direction { kUp, kRight, kDown, kLeft };

struct Port {
  ll idx;
  Direction side;

  bool operator==(const Port&) const = default;
};

struct Block {
  vector<Port> ports;
  vector<vector<ll>> costs;
};

struct Node {
  int i, j, p;

  bool operator==(const Node&) const = default;
};

struct NodeHash {
  size_t operator()(const Node& n) const {
    return (static_cast<size_t>(n.i) << 40) ^ (static_cast<size_t>(n.j) << 20) ^
           static_cast<size_t>(n.p);
  }
};

struct State {
  ll cost;
  Node node;
  bool operator>(const State& o) const { return cost > o.cost; }
};

struct OuterPort {
  Node childNode;
  Port port;
};

using BlockMap = unordered_map<char, Block>;
using MinPq = priority_queue<State, vector<State>, greater<State>>;

void getGraphMaps(const vector<string>& lines, GraphMap& base,
                  GraphMap& recursive) {
  int i{0};
  do {
    char label{lines[i++][6]};
    while (lines[++i] != "") {
      recursive[label].push_back(lines[i]);
    }
    while (++i < lines.size() && lines[i] != "") {
      base[label].push_back(lines[i]);
    }
    i += 2;
  } while (i < lines.size());
}

vector<OuterPort> findPorts(const Graph& graph, const BlockMap& blockMap,
                            const int level) {
  vector<OuterPort> nextPorts;
  for (int i{0}; i < 4; ++i) {
    Direction dir{i};
    if (dir == Direction::kLeft || dir == Direction::kRight) {
      int i{0};
      int j{
          static_cast<int>(dir == Direction::kLeft ? 0 : graph[0].size() - 1)};
      while (i < graph.size()) {
        auto tile{graph[i][j]};
        auto block{blockMap.at(tile)};
        for (int k{0}; k < block.ports.size(); ++k) {
          auto port{block.ports[k]};
          if (port.side == dir) {
            OuterPort op;
            op.port = {
                static_cast<ll>(pow(graph.size(), level - 1)) * i + port.idx,
                dir};
            op.childNode = {i, j, k};
            nextPorts.push_back(op);
          }
        }
        ++i;
      }
    } else {
      int i{static_cast<int>(dir == Direction::kUp ? 0 : graph[0].size() - 1)};
      int j{0};
      while (j < graph[i].size()) {
        auto tile{graph[i][j]};
        auto block{blockMap.at(tile)};
        for (int k{0}; k < block.ports.size(); ++k) {
          auto port{block.ports[k]};
          if (port.side == dir) {
            OuterPort op;
            op.port = {
                static_cast<ll>(pow(graph.size(), level - 1)) * j + port.idx,
                dir};
            op.childNode = {i, j, k};
            nextPorts.push_back(op);
          }
        }
        ++j;
      }
    }
  }

  return nextPorts;
}

Direction oppositeDirection(const Direction& dir) {
  return static_cast<Direction>((static_cast<int>(dir) + 2) % 4);
}

vector<pair<int, int>> getAlignedPorts(const Block& startBlock,
                                       const Direction& side, const int p,
                                       const Block& endBlock) {
  vector<pair<int, int>> ports;
  for (int i{0}; i < startBlock.costs[p].size(); ++i) {
    auto cost{startBlock.costs[p][i]};
    if (cost < 0) continue;

    auto port{startBlock.ports[i]};
    const auto startSide{port.side};
    const auto idx{port.idx};

    if (startSide != side) continue;

    for (int j{0}; j < endBlock.ports.size(); ++j) {
      const auto endPort{endBlock.ports[j]};
      const auto endSide{endPort.side};
      const auto endIdx{endPort.idx};
      if (startSide == oppositeDirection(endSide) && idx == endIdx)
        ports.push_back({i, j});
    }
  }

  return ports;
}

vector<vector<ll>> dijkstra(const Graph& graph,
                            const vector<OuterPort>& outerPorts,
                            const BlockMap& blockMap,
                            const unordered_map<Node, int, NodeHash>& nodeMap) {
  vector<vector<ll>> costs(outerPorts.size(),
                           vector<ll>(outerPorts.size(), -1));
  for (int p{0}; p < outerPorts.size(); ++p) {
    unordered_set<Node, NodeHash> visited;
    MinPq pq;
    pq.push({0, outerPorts[p].childNode});

    while (!pq.empty()) {
      auto state{pq.top()};
      pq.pop();
      if (visited.contains(state.node)) continue;

      const auto node{state.node};
      visited.insert(node);
      if (nodeMap.contains(node)) {
        int outerPort{nodeMap.at(node)};
        if (outerPort != p) {
          costs[p][outerPort] = state.cost;
          continue;
        }
      }

      const aoc::Position startPos{node.i, node.j};
      const auto currP{node.p};

      const auto startTile{graph[startPos.i][startPos.j]};
      const auto& startBlock{blockMap.at(startTile)};

      for (int i{0}; i < 4; ++i) {
        const auto dir{aoc::kDirections4[i]};
        const auto side{static_cast<Direction>(i)};
        auto pos{startPos + dir};

        if (!aoc::inBounds(graph, pos)) {
          for (int e{0}; e < startBlock.ports.size(); ++e) {
            Port endPort{startBlock.ports[e]};
            ll cost{startBlock.costs[currP][e]};
            if (cost >= 0 && endPort.side == static_cast<Direction>(i))
              pq.push({cost + state.cost, {startPos.i, startPos.j, e}});
          }
          continue;
        }

        const auto endTile{graph[pos.i][pos.j]};
        const auto& endBlock{blockMap.at(endTile)};
        auto aligned{getAlignedPorts(startBlock, side, currP, endBlock)};

        for (const auto a : aligned) {
          auto cost{state.cost + startBlock.costs[currP][a.first] + 1};
          Node endNode{pos.i, pos.j, a.second};
          pq.push({cost, endNode});
        }
      }
    }
  }

  return costs;
}

BlockMap initBlockMap() {
  BlockMap blockMap;
  vector<Port> ports;
  vector<vector<ll>> costs(4, vector<ll>(4, 0));

  for (int i{0}; i < 4; ++i) {
    ports.push_back({0, static_cast<Direction>(i)});
  }

  blockMap['.'] = Block(ports, costs);
  blockMap['#'] = Block({}, {});
  return blockMap;
}

Block buildBlock(const Graph& graph, const BlockMap& blockMap,
                 const int level) {
  const auto outerPorts{findPorts(graph, blockMap, level)};
  unordered_map<Node, int, NodeHash> nodeMap;
  for (int p{0}; p < outerPorts.size(); ++p) {
    nodeMap[outerPorts[p].childNode] = p;
  }

  const auto costs{dijkstra(graph, outerPorts, blockMap, nodeMap)};

  vector<int> keep;
  for (int p{0}; p < costs.size(); ++p) {
    for (const auto c : costs[p]) {
      if (c != -1) {
        keep.push_back(p);
        break;
      }
    }
  }

  Block block;
  for (const auto p : keep) {
    block.ports.push_back(outerPorts[p].port);
    block.costs.emplace_back();
    for (const auto q : keep) {
      block.costs.back().push_back(costs[p][q]);
    }
  }
  return block;
}

ll leftToRight(const Block& block) {
  ll best{-1};
  for (int l{0}; l < block.ports.size(); ++l) {
    if (block.ports[l].side != Direction::kLeft) continue;
    for (int r{0}; r < block.ports.size(); ++r) {
      if (block.ports[r].side != Direction::kRight) continue;
      const auto c{block.costs[l][r]};
      if (c >= 0 && (best < 0 || c < best)) best = c;
    }
  }
  return best;
}

int main(int argc, char* argv[]) {
  ifstream inf;
  aoc::getInput(argc, argv, inf);
  vector<string> lines{aoc::readLines(inf)};
  GraphMap base, recursive;
  getGraphMaps(lines, base, recursive);

  constexpr int kTopLevel{10};

  auto blockMap{initBlockMap()};
  BlockMap next;
  for (const auto& [room, graph] : base) {
    next[room] = buildBlock(graph, blockMap, 1);
  }
  blockMap = std::move(next);

  ll answer{-1};
  for (int level{2}; level <= kTopLevel; ++level) {
    BlockMap next;
    for (const auto& [room, graph] : recursive) {
      next[room] = buildBlock(graph, blockMap, level);
    }
    blockMap = std::move(next);

    answer = leftToRight(blockMap.at('T'));
  }

  cout << "Answer: " << answer << endl;
  return 0;
}
