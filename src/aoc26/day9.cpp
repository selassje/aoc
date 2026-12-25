module aoc26.day9;

import std;
import aoc.matrix;

using aoc::matrix::Matrix;
using aoc::matrix::Point;
using aoc26::day9::Input;
using aoc26::day9::Result;
using aoc26::day9::Tile;

namespace {

enum class Direction : std::uint8_t
{
  Up,
  Down,
  Left,
  Right,
};

constexpr std::array DIRECTIONS{
  Direction::Up,
  Direction::Down,
  Direction::Left,
  Direction::Right,
};

Direction
opposite(Direction direction)
{
  switch (direction) {
    case Direction::Up:
      return Direction::Down;
    case Direction::Down:
      return Direction::Up;
    case Direction::Left:
      return Direction::Right;
    case Direction::Right:
      return Direction::Left;
  }
  std::unreachable();
}

struct Shape
{
  Tile tile;
  std::uint64_t printTime;
  std::array<Direction, 2> connections;

  [[nodiscard]] bool connects(Direction direction) const
  {
    return std::ranges::contains(connections, direction);
  }
};

constexpr std::array SHAPES{
  Shape{
    .tile = Tile::Vertical,
    .printTime = 2,
    .connections = { Direction::Up, Direction::Down },
  },
  Shape{
    .tile = Tile::Horizontal,
    .printTime = 3,
    .connections = { Direction::Left, Direction::Right },
  },
  Shape{
    .tile = Tile::DownRight,
    .printTime = 5,
    .connections = { Direction::Down, Direction::Right },
  },
  Shape{
    .tile = Tile::DownLeft,
    .printTime = 7,
    .connections = { Direction::Down, Direction::Left },
  },
  Shape{
    .tile = Tile::UpRight,
    .printTime = 11,
    .connections = { Direction::Up, Direction::Right },
  },
  Shape{
    .tile = Tile::UpLeft,
    .printTime = 13,
    .connections = { Direction::Up, Direction::Left },
  },
};

constexpr std::uint64_t COLUMN_POSITION_FACTOR = 1000;

// Bit i set: the tile may still be SHAPES[i]. Obstructions have no bits.
using Candidates = std::bitset<SHAPES.size()>;

Candidates
initialCandidates(Tile tile)
{
  Candidates candidates{};
  if (tile == Tile::Damaged) {
    candidates.set();
  }
  for (const auto [i, shape] : std::views::enumerate(SHAPES)) {
    if (shape.tile == tile) {
      candidates.set(static_cast<std::size_t>(i));
    }
  }
  return candidates;
}

// The candidates that do (or, with connected false, don't) connect in
// direction.
Candidates
connectingIn(Direction direction, bool connected)
{
  Candidates candidates{};
  for (const auto [i, shape] : std::views::enumerate(SHAPES)) {
    if (shape.connects(direction) == connected) {
      candidates.set(static_cast<std::size_t>(i));
    }
  }
  return candidates;
}

std::optional<Point>
neighbour(const Matrix<Candidates>& grid, Point point, Direction direction)
{
  const auto [cols, rows] = grid.dimension();
  switch (direction) {
    case Direction::Up:
      return point.y == 0 ? std::nullopt
                          : std::optional{ Point{ point.x, point.y - 1 } };
    case Direction::Down:
      return point.y + 1 == rows
               ? std::nullopt
               : std::optional{ Point{ point.x, point.y + 1 } };
    case Direction::Left:
      return point.x == 0 ? std::nullopt
                          : std::optional{ Point{ point.x - 1, point.y } };
    case Direction::Right:
      return point.x + 1 == cols
               ? std::nullopt
               : std::optional{ Point{ point.x + 1, point.y } };
  }
  std::unreachable();
}

// Whether the tile at point must connect in direction: true or false if
// every candidate of the neighbour agrees, nullopt if that is still open.
// The board edge and obstructions never connect.
std::optional<bool>
mustConnect(const Matrix<Candidates>& grid, Point point, Direction direction)
{
  const auto next = neighbour(grid, point, direction);
  if (!next) {
    return false;
  }
  const auto& candidates = grid[*next];
  const auto towards = candidates & connectingIn(opposite(direction), true);
  if (towards == candidates) {
    return candidates.any();
  }
  if (towards.none()) {
    return false;
  }
  return std::nullopt;
}

// Narrows the candidates of every damaged tile until a full pass changes
// nothing.
void
deduce(Matrix<Candidates>& grid)
{
  const auto [cols, rows] = grid.dimension();
  bool changed = true;
  while (changed) {
    changed = false;
    for (std::size_t y = 0; y < rows; ++y) {
      for (std::size_t x = 0; x < cols; ++x) {
        const Point point{ x, y };
        auto& candidates = grid[point];
        if (candidates.count() <= 1) {
          continue;
        }
        for (const auto direction : DIRECTIONS) {
          if (const auto connected = mustConnect(grid, point, direction)) {
            const auto narrowed =
              candidates & connectingIn(direction, *connected);
            changed = changed || narrowed != candidates;
            candidates = narrowed;
          }
        }
      }
    }
  }
}

std::uint64_t
printTime(const Matrix<Candidates>& grid)
{
  const auto [cols, rows] = grid.dimension();
  std::uint64_t total = 0;
  for (std::size_t y = 0; y < rows; ++y) {
    for (std::size_t x = 0; x < cols; ++x) {
      const auto& candidates = grid[x, y];
      if (candidates.count() != 1) {
        continue;
      }
      const auto shape = static_cast<std::size_t>(
        std::countr_zero(static_cast<unsigned>(candidates.to_ulong())));
      const auto positionFactor = 1 + y + (COLUMN_POSITION_FACTOR * x);
      total += SHAPES.at(shape).printTime * positionFactor;
    }
  }
  return total;
}

}

namespace aoc26::day9 {

Result
solve(const Input& input)
{
  auto grid = Matrix<Candidates>{ input, initialCandidates };
  deduce(grid);
  return { .part1 = printTime(grid), .part2 = 0 };
}

}
