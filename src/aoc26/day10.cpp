module aoc26.day10;

import std;

using aoc26::day10::Input;
using aoc26::day10::Region;
using aoc26::day10::Result;
using aoc26::day10::Tile;

namespace {

using Cell = std::uint16_t;
using Cost = std::uint32_t;
// Positions of all robots.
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

constexpr std::size_t DIRECTION_COUNT = 4;

struct Graph
{
  std::vector<std::vector<Cell>> neighbours;
  // moves[direction][cell]: where a robot on cell ends up, walls stop it.
  std::array<std::vector<Cell>, DIRECTION_COUNT> moves;
  // predecessors[direction][cell]: cells that the move takes to cell.
  std::array<std::vector<std::vector<Cell>>, DIRECTION_COUNT> predecessors;
  std::vector<bool> isShelter;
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
  std::vector<std::size_t> indexOf{};
  Graph graph{};
  State shelters{};

  for (std::size_t row = 0; row < rows; ++row) {
    for (std::size_t col = 0; col < cols; ++col) {
      const Tile tile = region.at(row).at(col);
      if (tile == Tile::Crystal) {
        continue;
      }
      const auto cell = static_cast<Cell>(indexOf.size());
      cellAt.at((row * cols) + col) = cell;
      indexOf.push_back((row * cols) + col);
      graph.isShelter.push_back(tile == Tile::Shelter);
      if (tile == Tile::Robot) {
        graph.robots.push_back(cell);
      } else if (tile == Tile::Shelter) {
        shelters.push_back(cell);
      }
    }
  }

  const std::size_t cellCount = indexOf.size();
  graph.neighbours.resize(cellCount);
  for (auto& predecessors : graph.predecessors) {
    predecessors.resize(cellCount);
  }
  for (const auto [cell, index] : std::views::enumerate(indexOf)) {
    const std::size_t row = index / cols;
    const std::size_t col = index % cols;
    // Up, down, left, right.
    const std::array<std::optional<std::size_t>, DIRECTION_COUNT> targets{
      row > 0 ? std::optional{ index - cols } : std::nullopt,
      row + 1 < rows ? std::optional{ index + cols } : std::nullopt,
      col > 0 ? std::optional{ index - 1 } : std::nullopt,
      col + 1 < cols ? std::optional{ index + 1 } : std::nullopt,
    };
    const auto from = static_cast<Cell>(cell);
    for (const auto [direction, target] : std::views::enumerate(targets)) {
      const auto to = target ? cellAt.at(*target) : std::nullopt;
      const auto dir = static_cast<std::size_t>(direction);
      graph.moves.at(dir).push_back(to.value_or(from));
      graph.predecessors.at(dir).at(to.value_or(from)).push_back(from);
      if (to) {
        graph.neighbours.at(from).push_back(*to);
      }
    }
  }

  graph.distances = shelters | std::views::transform([&graph](Cell shelter) {
                      return distancesFrom(graph, shelter);
                    }) |
                    std::ranges::to<std::vector>();
  return graph;
}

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

// A* with a consistent heuristic. successors(state, visit) calls visit with
// every state one instruction away.
template<typename Heuristic, typename Successors, typename IsGoal>
Cost
aStar(State start,
      const Heuristic& heuristic,
      const Successors& successors,
      const IsGoal& isGoal)
{
  std::priority_queue<Node, std::vector<Node>, std::greater<>> open{};
  std::unordered_map<State, Cost, StateHash> best{};

  best.emplace(start, 0);
  open.push({ heuristic(start), 0, std::move(start) });

  while (!open.empty()) {
    const Node node = open.top();
    open.pop();
    if (node.cost > best.at(node.state)) {
      continue;
    }
    if (isGoal(node.state)) {
      return node.cost;
    }
    const Cost cost = node.cost + 1;
    successors(node.state, [&](State next) {
      const auto [it, inserted] = best.try_emplace(next, cost);
      if (!inserted) {
        if (it->second <= cost) {
          return;
        }
        it->second = cost;
      }
      const Cost estimate = cost + heuristic(next);
      open.push({ estimate, cost, std::move(next) });
    });
  }
  throw std::runtime_error("Robots cannot reach the shelters");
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
fewestInstructions(const Graph& graph)
{
  std::vector<Cost> dp(std::size_t{ 1 } << graph.robots.size());
  const auto heuristic = [&](const State& state) {
    return assignmentCost(graph, state, dp);
  };
  const auto successors = [&graph](const State& state, const auto& visit) {
    for (std::size_t robot = 0; robot < state.size(); ++robot) {
      for (const Cell target : graph.neighbours.at(state.at(robot))) {
        if (std::ranges::binary_search(state, target)) {
          continue;
        }
        State next = state;
        next.at(robot) = target;
        std::ranges::sort(next);
        visit(std::move(next));
      }
    }
  };
  // Robots are interchangeable: keep their positions sorted.
  State start = graph.robots;
  std::ranges::sort(start);
  return aStar(std::move(start), heuristic, successors, [&](const State& s) {
    return heuristic(s) == 0;
  });
}

// Exact broadcast cost for robots first and second alone: an admissible and
// consistent heuristic for the whole group.
struct PairTable
{
  std::size_t first;
  std::size_t second;
  std::size_t width;
  std::vector<Cost> costs;
};

// Every robot has a compartment of its own, so robots never block each other.
struct Compartments
{
  std::vector<std::vector<Cell>> cells;
  std::vector<std::size_t> localIndex;
};

Compartments
compartmentsOf(const Graph& graph)
{
  Compartments compartments{
    .cells = {},
    .localIndex = std::vector<std::size_t>(graph.neighbours.size(), 0),
  };
  for (const Cell robot : graph.robots) {
    std::vector<Cell> cells{ robot };
    std::vector<bool> seen(graph.neighbours.size(), false);
    seen.at(robot) = true;
    for (std::size_t i = 0; i < cells.size(); ++i) {
      compartments.localIndex.at(cells.at(i)) = i;
      for (const Cell next : graph.neighbours.at(cells.at(i))) {
        if (!seen.at(next)) {
          seen.at(next) = true;
          cells.push_back(next);
        }
      }
    }
    compartments.cells.push_back(std::move(cells));
  }
  return compartments;
}

PairTable
buildPairTable(const Graph& graph,
               const Compartments& compartments,
               std::size_t first,
               std::size_t second)
{
  const auto& firstCells = compartments.cells.at(first);
  const auto& secondCells = compartments.cells.at(second);
  PairTable table{
    .first = first,
    .second = second,
    .width = secondCells.size(),
    .costs =
      std::vector<Cost>(firstCells.size() * secondCells.size(), UNREACHABLE),
  };
  const auto slot = [&](Cell a, Cell b) -> Cost& {
    return table.costs.at((compartments.localIndex.at(a) * table.width) +
                          compartments.localIndex.at(b));
  };

  // Reverse BFS from every pair of shelters.
  std::queue<std::pair<Cell, Cell>> queue{};
  for (const Cell a : firstCells) {
    for (const Cell b : secondCells) {
      if (graph.isShelter.at(a) && graph.isShelter.at(b)) {
        slot(a, b) = 0;
        queue.emplace(a, b);
      }
    }
  }
  while (!queue.empty()) {
    const auto [a, b] = queue.front();
    queue.pop();
    const Cost cost = slot(a, b) + 1;
    for (const auto& predecessors : graph.predecessors) {
      for (const Cell previousA : predecessors.at(a)) {
        for (const Cell previousB : predecessors.at(b)) {
          Cost& previous = slot(previousA, previousB);
          if (previous == UNREACHABLE) {
            previous = cost;
            queue.emplace(previousA, previousB);
          }
        }
      }
    }
  }
  return table;
}

Cost
fewestBroadcasts(const Graph& graph)
{
  const Compartments compartments = compartmentsOf(graph);
  std::vector<PairTable> tables{};
  for (std::size_t first = 0; first < graph.robots.size(); ++first) {
    for (std::size_t second = first + 1; second < graph.robots.size();
         ++second) {
      tables.push_back(buildPairTable(graph, compartments, first, second));
    }
  }

  const auto heuristic = [&](const State& state) {
    Cost estimate = 0;
    for (const PairTable& table : tables) {
      const std::size_t a = compartments.localIndex.at(state.at(table.first));
      const std::size_t b = compartments.localIndex.at(state.at(table.second));
      estimate = std::max(estimate, table.costs.at((a * table.width) + b));
    }
    return estimate;
  };
  const auto successors = [&graph](const State& state, const auto& visit) {
    for (const auto& move : graph.moves) {
      State next =
        state |
        std::views::transform([&move](Cell cell) { return move.at(cell); }) |
        std::ranges::to<std::vector>();
      if (next != state) {
        visit(std::move(next));
      }
    }
  };
  const auto isGoal = [&graph](const State& state) {
    return std::ranges::all_of(
      state, [&graph](Cell cell) { return graph.isShelter.at(cell); });
  };
  return aStar(graph.robots, heuristic, successors, isGoal);
}

}

namespace aoc26::day10 {

Result
solve(const Input& input)
{
  Result result{ .part1 = 1, .part2 = 1 };
  for (const Region& region : input) {
    const Graph graph = buildGraph(region);
    result.part1 *= fewestInstructions(graph);
    result.part2 *= fewestBroadcasts(graph);
  }
  return result;
}

}
