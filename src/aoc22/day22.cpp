#include "aoc22/day22.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

namespace aoc22::day22 {

namespace {

constexpr std::size_t ROW_FACTOR = 1000;
constexpr std::size_t COLUMN_FACTOR = 4;

struct Offset
{
  std::ptrdiff_t row;
  std::ptrdiff_t col;
};

// Indexed by facing: right, down, left, up.
constexpr std::array<Offset, 4> STEPS{
  Offset{ .row = 0, .col = 1 },
  Offset{ .row = 1, .col = 0 },
  Offset{ .row = 0, .col = -1 },
  Offset{ .row = -1, .col = 0 },
};

struct State
{
  std::ptrdiff_t row;
  std::ptrdiff_t col;
  std::size_t facing;
};

Tile
tileAt(const Board& board, std::ptrdiff_t row, std::ptrdiff_t col)
{
  if (row < 0 || col < 0) {
    return Tile::Void;
  }
  const auto r = static_cast<std::size_t>(row);
  const auto c = static_cast<std::size_t>(col);
  if (r >= board.size() || c >= board.at(r).size()) {
    return Tile::Void;
  }
  return board.at(r).at(c);
}

// Off the board, reappear at the opposite edge of the same row or column.
State
wrapFlat(const Board& board, const State& state)
{
  const Offset step = STEPS.at(state.facing);
  State wrapped = state;
  while (tileAt(board, wrapped.row - step.row, wrapped.col - step.col) !=
         Tile::Void) {
    wrapped.row -= step.row;
    wrapped.col -= step.col;
  }
  return wrapped;
}

using Vector = std::array<int, 3>;

Vector
negate(const Vector& vector)
{
  return { -vector.at(0), -vector.at(1), -vector.at(2) };
}

// A square of the board folded into a cube face: its outward normal and
// where the map's right and down point to on the cube.
struct Face
{
  std::size_t blockRow;
  std::size_t blockCol;
  Vector normal;
  Vector right;
  Vector down;

  // Where moving with the facing on the map points to on the cube.
  [[nodiscard]] Vector towards(std::size_t facing) const
  {
    switch (facing) {
      case 0:
        return right;
      case 1:
        return down;
      case 2:
        return negate(right);
      default:
        return negate(down);
    }
  }
};

// The board folded into a cube along the edges between its faces.
class Cube
{
public:
  explicit Cube(const Board& board)
  {
    const auto tiles = std::ranges::fold_left(
      board, std::size_t{ 0 }, [](std::size_t count, const auto& row) {
        return count + row.size() -
               static_cast<std::size_t>(std::ranges::count(row, Tile::Void));
      });
    while ((m_size + 1) * (m_size + 1) * FACE_COUNT <= tiles) {
      ++m_size;
    }
    if (m_size == 0 || m_size * m_size * FACE_COUNT != tiles) {
      throw std::invalid_argument("The board is not a cube net");
    }
    fold(board);
  }

  // The state across the cube edge in front of state.
  [[nodiscard]] State wrap(const State& state) const
  {
    const auto row = static_cast<std::size_t>(state.row);
    const auto col = static_cast<std::size_t>(state.col);
    const Face& from = faceAt(row / m_size, col / m_size);
    const std::size_t localRow = row % m_size;
    const std::size_t localCol = col % m_size;

    const bool horizontal = state.facing % 2 == 0;
    const Vector& fromAlong = horizontal ? from.down : from.right;
    const std::size_t along = horizontal ? localRow : localCol;

    const Vector exit = from.towards(state.facing);
    const auto to = std::ranges::find(m_faces, exit, &Face::normal);
    if (to == m_faces.end()) {
      throw std::logic_error("No face across the edge");
    }
    // Over the edge you move into the cube, away from the face you left.
    const Vector heading = negate(from.normal);
    std::size_t facing = 0;
    while (to->towards(facing) != heading) {
      ++facing;
    }
    const bool toHorizontal = facing % 2 == 0;
    const Vector& toAlong = toHorizontal ? to->down : to->right;
    const std::size_t offset =
      toAlong == fromAlong ? along : m_size - 1 - along;

    const std::size_t last = m_size - 1;
    std::size_t toRow = offset;
    std::size_t toCol = offset;
    switch (facing) {
      case 0:
        toCol = 0;
        break;
      case 1:
        toRow = 0;
        break;
      case 2:
        toCol = last;
        break;
      default:
        toRow = last;
        break;
    }
    return {
      .row = static_cast<std::ptrdiff_t>((to->blockRow * m_size) + toRow),
      .col = static_cast<std::ptrdiff_t>((to->blockCol * m_size) + toCol),
      .facing = facing,
    };
  }

private:
  static constexpr std::size_t FACE_COUNT = 6;

  [[nodiscard]] const Face& faceAt(std::size_t blockRow,
                                   std::size_t blockCol) const
  {
    const auto face = std::ranges::find_if(m_faces, [&](const Face& candidate) {
      return candidate.blockRow == blockRow && candidate.blockCol == blockCol;
    });
    if (face == m_faces.end()) {
      throw std::logic_error("No face there");
    }
    return *face;
  }

  // Breadth-first over faces that touch on the board, rolling the cube over
  // each shared edge.
  void fold(const Board& board)
  {
    const auto isFace = [&](std::ptrdiff_t blockRow, std::ptrdiff_t blockCol) {
      const auto size = static_cast<std::ptrdiff_t>(m_size);
      return tileAt(board, blockRow * size, blockCol * size) != Tile::Void;
    };
    const auto first = std::ranges::find_if(
      board.front(), [](Tile tile) { return tile != Tile::Void; });
    m_faces.push_back({
      .blockRow = 0,
      .blockCol =
        static_cast<std::size_t>(std::distance(board.front().begin(), first)) /
        m_size,
      .normal = { 0, 0, 1 },
      .right = { 1, 0, 0 },
      .down = { 0, 1, 0 },
    });
    for (std::size_t next = 0; next < m_faces.size(); ++next) {
      const Face face = m_faces.at(next);
      for (std::size_t facing = 0; facing < STEPS.size(); ++facing) {
        const Offset step = STEPS.at(facing);
        const auto blockRow =
          static_cast<std::ptrdiff_t>(face.blockRow) + step.row;
        const auto blockCol =
          static_cast<std::ptrdiff_t>(face.blockCol) + step.col;
        const bool known =
          std::ranges::any_of(m_faces, [&](const Face& candidate) {
            return std::cmp_equal(candidate.blockRow, blockRow) &&
                   std::cmp_equal(candidate.blockCol, blockCol);
          });
        if (known || !isFace(blockRow, blockCol)) {
          continue;
        }
        Face rolled = face;
        rolled.blockRow = static_cast<std::size_t>(blockRow);
        rolled.blockCol = static_cast<std::size_t>(blockCol);
        // The neighbour's normal is where the shared edge points to, and
        // the way across the edge now points back into the cube.
        rolled.normal = face.towards(facing);
        if (facing % 2 == 0) {
          rolled.right = facing == 0 ? negate(face.normal) : face.normal;
        } else {
          rolled.down = facing == 1 ? negate(face.normal) : face.normal;
        }
        m_faces.push_back(rolled);
      }
    }
    if (m_faces.size() != FACE_COUNT) {
      throw std::invalid_argument("The board is not a cube net");
    }
  }

  std::size_t m_size = 0;
  std::vector<Face> m_faces;
};

// Follows the path, wrapping off the board with wrap(board, state), which
// gives the state on the other side of the edge in front of state.
template<typename Wrap>
std::size_t
password(const Input& input, const Wrap& wrap)
{
  const Board& board = input.board;
  if (board.empty()) {
    throw std::invalid_argument("Empty board");
  }
  const auto start = std::ranges::find(board.front(), Tile::Open);
  if (start == board.front().end()) {
    throw std::invalid_argument("No open tile in the top row");
  }
  State state{
    .row = 0,
    .col = std::distance(board.front().begin(), start),
    .facing = 0,
  };

  for (const Instruction& instruction : input.path) {
    if (const auto* const turn = std::get_if<Turn>(&instruction)) {
      const std::size_t quarter = *turn == Turn::Right ? 1 : STEPS.size() - 1;
      state.facing = (state.facing + quarter) % STEPS.size();
      continue;
    }
    for (std::size_t tiles = std::get<std::size_t>(instruction); tiles > 0;
         --tiles) {
      const Offset step = STEPS.at(state.facing);
      State next{
        .row = state.row + step.row,
        .col = state.col + step.col,
        .facing = state.facing,
      };
      if (tileAt(board, next.row, next.col) == Tile::Void) {
        next = wrap(board, state);
      }
      if (tileAt(board, next.row, next.col) == Tile::Wall) {
        break;
      }
      state = next;
    }
  }
  return (ROW_FACTOR * static_cast<std::size_t>(state.row + 1)) +
         (COLUMN_FACTOR * static_cast<std::size_t>(state.col + 1)) +
         state.facing;
}

}

Result
solve(const Input& input)
{
  const Cube cube{ input.board };
  return {
    .part1 = password(input, wrapFlat),
    .part2 = password(input,
                      [&cube](const Board& /*board*/, const State& state) {
                        return cube.wrap(state);
                      }),
  };
}

}
