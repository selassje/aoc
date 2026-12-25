module aoc26.day9;

import std;
import aoc.matrix;

using aoc::matrix::Dimension;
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
neighbour(Dimension dimension, Point point, Direction direction)
{
  const auto [cols, rows] = dimension;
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
  const auto next = neighbour(grid.dimension(), point, direction);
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

// Part 2 works on the links between neighbouring traces: each trace needs
// exactly two links on, and the links on must form a single loop through
// every trace.
enum class Link : std::uint8_t
{
  Unknown,
  On,
  Off,
};

struct Cell
{
  Point point;
  // Index into the links, per Direction; nullopt at the board edge and next
  // to obstructions.
  std::array<std::optional<std::size_t>, DIRECTIONS.size()> links;
};

struct LinkEnds
{
  std::size_t first;
  std::size_t second;
};

struct Board
{
  Dimension dimension;
  std::vector<Cell> cells;
  std::vector<LinkEnds> ends;
  std::vector<Link> links;
};

class DisjointSets
{
public:
  explicit DisjointSets(std::size_t count)
    : m_parent(std::views::iota(std::size_t{ 0 }, count) |
               std::ranges::to<std::vector>())
    , m_size(count, 1)
  {
  }

  std::size_t find(std::size_t i)
  {
    while (m_parent.at(i) != i) {
      m_parent.at(i) = m_parent.at(m_parent.at(i));
      i = m_parent.at(i);
    }
    return i;
  }

  // Returns false if a and b were already in the same set.
  bool unite(std::size_t a, std::size_t b)
  {
    a = find(a);
    b = find(b);
    if (a == b) {
      return false;
    }
    if (m_size.at(a) < m_size.at(b)) {
      std::swap(a, b);
    }
    m_parent.at(b) = a;
    m_size.at(a) += m_size.at(b);
    return true;
  }

  std::size_t sizeOf(std::size_t i) { return m_size.at(find(i)); }

private:
  std::vector<std::size_t> m_parent;
  std::vector<std::size_t> m_size;
};

const Shape&
shapeOf(Tile tile)
{
  const auto* const shape = std::ranges::find(SHAPES, tile, &Shape::tile);
  if (shape == SHAPES.end()) {
    throw std::invalid_argument("Tile is not a trace");
  }
  return *shape;
}

auto&
linkIn(Cell& cell, Direction direction)
{
  return cell.links.at(std::to_underlying(direction));
}

const auto&
linkIn(const Cell& cell, Direction direction)
{
  return cell.links.at(std::to_underlying(direction));
}

Board
buildBoard(const Input& input)
{
  const Dimension dimension{
    .cols = input.front().size(),
    .rows = input.size(),
  };
  Board board{ .dimension = dimension, .cells = {}, .ends = {}, .links = {} };

  Matrix<std::optional<std::size_t>> cellAt{ dimension, std::nullopt };
  for (std::size_t y = 0; y < dimension.rows; ++y) {
    for (std::size_t x = 0; x < dimension.cols; ++x) {
      if (input.at(y).at(x) != Tile::Obstruction) {
        cellAt[x, y] = board.cells.size();
        board.cells.push_back(Cell{ .point = { x, y }, .links = {} });
      }
    }
  }

  for (std::size_t i = 0; i < board.cells.size(); ++i) {
    for (const auto direction : { Direction::Right, Direction::Down }) {
      const auto next =
        neighbour(dimension, board.cells.at(i).point, direction);
      if (!next) {
        continue;
      }
      const auto neighbourCell = cellAt[*next];
      if (!neighbourCell) {
        continue;
      }
      const auto j = *neighbourCell;
      linkIn(board.cells.at(i), direction) = board.ends.size();
      linkIn(board.cells.at(j), opposite(direction)) = board.ends.size();
      board.ends.push_back({ .first = i, .second = j });
    }
  }
  board.links.assign(board.ends.size(), Link::Unknown);

  for (const auto& cell : board.cells) {
    const auto tile = input.at(cell.point.y).at(cell.point.x);
    if (tile == Tile::Damaged) {
      continue;
    }
    const auto& shape = shapeOf(tile);
    for (const auto direction : DIRECTIONS) {
      const auto wanted = shape.connects(direction) ? Link::On : Link::Off;
      const auto& link = linkIn(cell, direction);
      if (!link) {
        if (wanted == Link::On) {
          throw std::runtime_error("Trace connects to nothing");
        }
        continue;
      }
      auto& state = board.links.at(*link);
      if (state != Link::Unknown && state != wanted) {
        throw std::runtime_error("Traces disagree about a link");
      }
      state = wanted;
    }
  }
  return board;
}

// Turns links off next to traces that already have two, and on where a
// trace has only two possible links left. Returns false on a contradiction.
bool
settleDegrees(const Board& board, std::vector<Link>& links, bool& changed)
{
  for (const auto& cell : board.cells) {
    std::size_t on = 0;
    std::size_t unknown = 0;
    for (const auto& link : cell.links) {
      if (!link) {
        continue;
      }
      if (links.at(*link) == Link::On) {
        ++on;
      } else if (links.at(*link) == Link::Unknown) {
        ++unknown;
      }
    }
    if (on > 2 || on + unknown < 2) {
      return false;
    }
    if (unknown == 0 || (on < 2 && on + unknown > 2)) {
      continue;
    }
    const auto settled = on == 2 ? Link::Off : Link::On;
    for (const auto& link : cell.links) {
      if (link && links.at(*link) == Link::Unknown) {
        links.at(*link) = settled;
        changed = true;
      }
    }
  }
  return true;
}

// Turns off every link that would close a loop not covering every trace.
// Returns false if the links on already close such a loop.
bool
preventSmallLoops(const Board& board, std::vector<Link>& links, bool& changed)
{
  const auto count = board.cells.size();
  DisjointSets pieces{ count };
  for (const auto& [state, ends] : std::views::zip(links, board.ends)) {
    if (state == Link::On && !pieces.unite(ends.first, ends.second) &&
        pieces.sizeOf(ends.first) != count) {
      return false;
    }
  }
  for (auto&& [state, ends] : std::views::zip(links, board.ends)) {
    if (state == Link::Unknown &&
        pieces.find(ends.first) == pieces.find(ends.second) &&
        pieces.sizeOf(ends.first) != count) {
      state = Link::Off;
      changed = true;
    }
  }
  return true;
}

bool
propagate(const Board& board, std::vector<Link>& links)
{
  bool changed = true;
  while (changed) {
    changed = false;
    if (!settleDegrees(board, links, changed) ||
        !preventSmallLoops(board, links, changed)) {
      return false;
    }
  }
  return true;
}

// Deduces what it can, then guesses an unknown link and backtracks on a
// contradiction. On success links holds the solved loop.
bool
search(const Board& board, std::vector<Link>& links)
{
  if (!propagate(board, links)) {
    return false;
  }
  const auto unknown = std::ranges::find(links, Link::Unknown);
  if (unknown == links.end()) {
    return true;
  }
  const auto index = static_cast<std::size_t>(unknown - links.begin());
  for (const auto guess : { Link::On, Link::Off }) {
    auto attempt = links;
    attempt.at(index) = guess;
    if (search(board, attempt)) {
      links = std::move(attempt);
      return true;
    }
  }
  return false;
}

// The single shape each trace takes with the given links.
Matrix<Candidates>
shapesOf(const Board& board, const std::vector<Link>& links)
{
  Matrix<Candidates> grid{ board.dimension, Candidates{} };
  for (const auto& cell : board.cells) {
    auto shape = Candidates{}.set();
    for (const auto direction : DIRECTIONS) {
      const auto& link = linkIn(cell, direction);
      const bool on = link && links.at(*link) == Link::On;
      shape &= connectingIn(direction, on);
    }
    grid[cell.point] = shape;
  }
  return grid;
}

std::uint64_t
repairedPrintTime(const Input& input)
{
  const auto board = buildBoard(input);
  auto links = board.links;
  if (!search(board, links)) {
    throw std::runtime_error("No single loop through every trace");
  }
  return printTime(shapesOf(board, links));
}

}

namespace aoc26::day9 {

Result
solve(const Input& input)
{
  auto grid = Matrix<Candidates>{ input, initialCandidates };
  deduce(grid);
  return { .part1 = printTime(grid), .part2 = repairedPrintTime(input) };
}

}
