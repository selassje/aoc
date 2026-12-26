module aoc26.day10;

import std;

using aoc26::day10::Input;
using aoc26::day10::Region;
using aoc26::day10::Result;
using aoc26::day10::Tile;

namespace {

using Cell = std::uint16_t;
using Cost = std::uint32_t;
// Sorted positions of all robots: robots are interchangeable.
using State = std::vector<Cell>;

constexpr Cost UNREACHABLE = std::numeric_limits<Cost>::max() / 2;

struct StateHash
{
  std::size_t operator()(const State& state) const noexcept
  {
    constexpr std::size_t fnvOffset = 14695981039346656037ULL;
    constexpr std::size_t fnvPrime = 1099511628211ULL;
    std::size_t hash = fnvOffset;
    for (const Cell cell : state) {
      hash = (hash ^ cell) * fnvPrime;
    }
    return hash;
  }
};

struct Graph
{
  std::vector<std::vector<Cell>> neighbours;
  // distances[shelter][cell], ignoring other robots.
  std::vector<std::vector<Cost>> distances;
  State robots;
};

std::vector<Cost>
distancesFrom(const Graph& graph, Cell source)
{
  std::vector<Cost> distances(graph.neighbours.size(), UNREACHABLE);
  std::queue<Cell> queue{};
  distances.at(source) = 0;
  queue.push(source);
  while (!queue.empty()) {
    const Cell cell = queue.front();
    queue.pop();
    for (const Cell next : graph.neighbours.at(cell)) {
      if (distances.at(next) == UNREACHABLE) {
        distances.at(next) = distances.at(cell) + 1;
        queue.push(next);
      }
    }
  }
  return distances;
}

Graph
buildGraph(const Region& region)
{
  const std::size_t rows = region.size();
  const std::size_t cols = region.front().size();
  std::vector<std::optional<Cell>> cellAt(rows * cols);
  Graph graph{};
  State shelters{};

  for (std::size_t row = 0; row < rows; ++row) {
    for (std::size_t col = 0; col < cols; ++col) {
      const Tile tile = region.at(row).at(col);
      if (tile == Tile::Crystal) {
        continue;
      }
      const auto cell = static_cast<Cell>(graph.neighbours.size());
      cellAt.at((row * cols) + col) = cell;
      graph.neighbours.emplace_back();
      if (tile == Tile::Robot) {
        graph.robots.push_back(cell);
      } else if (tile == Tile::Shelter) {
        shelters.push_back(cell);
      }
    }
  }

  const auto link = [&](std::size_t from, std::size_t to) {
    if (cellAt.at(from) && cellAt.at(to)) {
      graph.neighbours.at(*cellAt.at(from)).push_back(*cellAt.at(to));
      graph.neighbours.at(*cellAt.at(to)).push_back(*cellAt.at(from));
    }
  };
  for (std::size_t row = 0; row < rows; ++row) {
    for (std::size_t col = 0; col < cols; ++col) {
      const std::size_t index = (row * cols) + col;
      if (col + 1 < cols) {
        link(index, index + 1);
      }
      if (row + 1 < rows) {
        link(index, index + cols);
      }
    }
  }

  graph.distances = shelters | std::views::transform([&graph](Cell shelter) {
                      return distancesFrom(graph, shelter);
                    }) |
                    std::ranges::to<std::vector>();
  return graph;
}

// Cheapest assignment of robots to distinct shelters, ignoring collisions:
// an admissible and consistent A* heuristic. Bitmask DP over shelters.
Cost
assignmentCost(const Graph& graph, const State& robots, std::vector<Cost>& dp)
{
  const std::size_t count = robots.size();
  const std::size_t full = (std::size_t{ 1 } << count) - 1;
  std::ranges::fill(dp, UNREACHABLE);
  dp.at(0) = 0;
  for (std::size_t mask = 0; mask < full; ++mask) {
    if (dp.at(mask) >= UNREACHABLE) {
      continue;
    }
    const auto robot = robots.at(static_cast<std::size_t>(std::popcount(mask)));
    for (std::size_t shelter = 0; shelter < count; ++shelter) {
      const std::size_t bit = std::size_t{ 1 } << shelter;
      if ((mask & bit) == 0) {
        Cost& next = dp.at(mask | bit);
        next =
          std::min(next, dp.at(mask) + graph.distances.at(shelter).at(robot));
      }
    }
  }
  return dp.at(full);
}

Cost
fewestInstructions(const Region& region)
{
  const Graph graph = buildGraph(region);
  std::vector<Cost> dp(std::size_t{ 1 } << graph.robots.size());

  // Ties on the estimate go to the deeper node, so when the heuristic is exact
  // the search walks straight to the goal instead of flooding the plateau.
  struct Node
  {
    Cost estimate;
    Cost cost;
    State state;
    bool operator>(const Node& other) const
    {
      return std::tie(estimate, other.cost) > std::tie(other.estimate, cost);
    }
  };
  std::priority_queue<Node, std::vector<Node>, std::greater<>> open{};
  std::unordered_map<State, Cost, StateHash> best{};

  State start = graph.robots;
  std::ranges::sort(start);
  best.emplace(start, 0);
  open.push({ assignmentCost(graph, start, dp), 0, std::move(start) });

  while (!open.empty()) {
    const Node node = open.top();
    open.pop();
    if (node.cost > best.at(node.state)) {
      continue;
    }
    if (node.estimate == node.cost) {
      return node.cost;
    }
    for (std::size_t robot = 0; robot < node.state.size(); ++robot) {
      for (const Cell target : graph.neighbours.at(node.state.at(robot))) {
        if (std::ranges::binary_search(node.state, target)) {
          continue;
        }
        State next = node.state;
        next.at(robot) = target;
        std::ranges::sort(next);
        const Cost cost = node.cost + 1;
        const auto [it, inserted] = best.try_emplace(next, cost);
        if (!inserted) {
          if (it->second <= cost) {
            continue;
          }
          it->second = cost;
        }
        const Cost heuristic = assignmentCost(graph, next, dp);
        open.push({ cost + heuristic, cost, std::move(next) });
      }
    }
  }
  throw std::runtime_error("Robots cannot reach the shelters");
}

}

namespace aoc26::day10 {

Result
solve(const Input& input)
{
  const auto part1 = std::ranges::fold_left(
    input, std::uint64_t{ 1 }, [](std::uint64_t product, const Region& region) {
      return product * fewestInstructions(region);
    });
  return { .part1 = part1, .part2 = 0 };
}

}
