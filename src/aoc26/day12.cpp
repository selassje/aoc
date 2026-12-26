module aoc26.day12;

import std;

using aoc26::day12::Input;
using aoc26::day12::Result;
using aoc26::day12::Room;
using aoc26::day12::Tile;

namespace {

constexpr std::size_t EXPANSIONS = 8;
constexpr char WORKSHOP = 'T';

using Cost = std::uint64_t;
constexpr Cost UNREACHABLE = std::numeric_limits<Cost>::max();

// Every room has a single doorway in the middle of each side. A block (a room
// fully expanded to some level) is entered and left through the doorways in
// the middle of its sides: those of the sub-blocks in the middle of its
// border, all the way down.
enum class Side : std::uint8_t
{
  Left,
  Right,
  Top,
  Bottom,
};
constexpr std::size_t SIDE_COUNT = 4;
constexpr std::array SIDES{
  Side::Left,
  Side::Right,
  Side::Top,
  Side::Bottom,
};

std::size_t
index(Side side)
{
  return static_cast<std::size_t>(side);
}

// distances[from][to] between the middle doorways of a block's sides.
using Distances = std::array<std::array<Cost, SIDE_COUNT>, SIDE_COUNT>;

struct Position
{
  std::size_t row;
  std::size_t col;
  bool operator==(const Position&) const = default;
};

Position
doorway(Side side, std::size_t size)
{
  const std::size_t middle = size / 2;
  switch (side) {
    case Side::Left:
      return { .row = middle, .col = 0 };
    case Side::Right:
      return { .row = middle, .col = size - 1 };
    case Side::Top:
      return { .row = 0, .col = middle };
    case Side::Bottom:
      return { .row = size - 1, .col = middle };
  }
  std::unreachable();
}

Distances
mundaneDistances(const Room& room)
{
  const auto& tiles = room.mundane;
  const std::size_t size = tiles.size();
  Distances distances{};
  for (const Side from : SIDES) {
    std::vector<Cost> steps(size * size, UNREACHABLE);
    const Position start = doorway(from, size);
    if (tiles.at(start.row).at(start.col) != Tile::Empty) {
      throw std::invalid_argument("Doorway is not in the middle of a side");
    }
    std::queue<Position> queue{};
    steps.at((start.row * size) + start.col) = 0;
    queue.push(start);
    while (!queue.empty()) {
      const auto [row, col] = queue.front();
      queue.pop();
      const Cost next = steps.at((row * size) + col) + 1;
      const auto visit = [&](std::size_t r, std::size_t c) {
        Cost& cell = steps.at((r * size) + c);
        if (tiles.at(r).at(c) == Tile::Empty && cell == UNREACHABLE) {
          cell = next;
          queue.push({ .row = r, .col = c });
        }
      };
      if (row > 0) {
        visit(row - 1, col);
      }
      if (row + 1 < size) {
        visit(row + 1, col);
      }
      if (col > 0) {
        visit(row, col - 1);
      }
      if (col + 1 < size) {
        visit(row, col + 1);
      }
    }
    for (const Side to : SIDES) {
      const Position end = doorway(to, size);
      distances.at(index(from)).at(index(to)) =
        steps.at((end.row * size) + end.col);
    }
  }
  return distances;
}

// One level up: a block made of the room's recursive diagram of sub-blocks,
// whose distances are known. Dijkstra over the doorways of the sub-blocks,
// where facing doorways of neighbouring sub-blocks are a step apart.
Distances
expandedDistances(const Room& room,
                  const std::unordered_map<char, Distances>& subDistances)
{
  const std::size_t size = room.recursive.size();
  const auto node = [size](std::size_t row, std::size_t col, Side side) {
    return (((row * size) + col) * SIDE_COUNT) + index(side);
  };
  const auto inner = [&](std::size_t row, std::size_t col) -> const Distances& {
    return subDistances.at(room.recursive.at(row).at(col));
  };

  Distances distances{};
  for (const Side from : SIDES) {
    using Entry = std::pair<Cost, std::size_t>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<>> open{};
    std::vector<Cost> best(size * size * SIDE_COUNT, UNREACHABLE);
    const auto relax = [&](std::size_t target, Cost cost) {
      if (cost < best.at(target)) {
        best.at(target) = cost;
        open.emplace(cost, target);
      }
    };
    const Position start = doorway(from, size);
    relax(node(start.row, start.col, from), 0);

    while (!open.empty()) {
      const auto [cost, current] = open.top();
      open.pop();
      if (cost > best.at(current)) {
        continue;
      }
      const std::size_t cell = current / SIDE_COUNT;
      const std::size_t row = cell / size;
      const std::size_t col = cell % size;
      const Side side = SIDES.at(current % SIDE_COUNT);

      const auto& through = inner(row, col).at(index(side));
      for (const Side exit : SIDES) {
        if (through.at(index(exit)) != UNREACHABLE) {
          relax(node(row, col, exit), cost + through.at(index(exit)));
        }
      }
      switch (side) {
        case Side::Left:
          if (col > 0) {
            relax(node(row, col - 1, Side::Right), cost + 1);
          }
          break;
        case Side::Right:
          if (col + 1 < size) {
            relax(node(row, col + 1, Side::Left), cost + 1);
          }
          break;
        case Side::Top:
          if (row > 0) {
            relax(node(row - 1, col, Side::Bottom), cost + 1);
          }
          break;
        case Side::Bottom:
          if (row + 1 < size) {
            relax(node(row + 1, col, Side::Top), cost + 1);
          }
          break;
      }
    }
    for (const Side to : SIDES) {
      const Position end = doorway(to, size);
      distances.at(index(from)).at(index(to)) =
        best.at(node(end.row, end.col, to));
    }
  }
  return distances;
}

}

namespace aoc26::day12 {

std::uint64_t
fewestSteps(const Input& input, std::size_t expansions)
{
  std::unordered_map<char, Distances> distances{};
  for (const Room& room : input) {
    distances.emplace(room.name, mundaneDistances(room));
  }
  // The workshop is room T in recursive mode after the expansions: one
  // level more than the expansions above the mundane rooms.
  for (std::size_t level = 0; level <= expansions; ++level) {
    std::unordered_map<char, Distances> next{};
    for (const Room& room : input) {
      next.emplace(room.name, expandedDistances(room, distances));
    }
    distances = std::move(next);
  }
  const Cost steps =
    distances.at(WORKSHOP).at(index(Side::Left)).at(index(Side::Right));
  if (steps == UNREACHABLE) {
    throw std::runtime_error("The workshop cannot be crossed");
  }
  return steps;
}

Result
solve(const Input& input)
{
  return { .part1 = fewestSteps(input, EXPANSIONS) };
}

}
