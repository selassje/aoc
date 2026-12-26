#include "aoc22/day24.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <utility>
#include <vector>

namespace aoc22::day24 {

namespace {

struct Position
{
  std::size_t row;
  std::size_t col;
  bool operator==(const Position&) const = default;
};

struct Offset
{
  std::ptrdiff_t row;
  std::ptrdiff_t col;
};

// Wait, or step up, down, left or right.
constexpr std::array<Offset, 5> MOVES{
  Offset{ .row = 0, .col = 0 }, Offset{ .row = -1, .col = 0 },
  Offset{ .row = 1, .col = 0 }, Offset{ .row = 0, .col = -1 },
  Offset{ .row = 0, .col = 1 },
};

struct Trip
{
  Position from;
  Position to;
  std::size_t start;
};

// The walled valley; blizzards wrap around inside the walls.
class Valley
{
public:
  explicit Valley(const Input& map)
    : m_map{ map }
    , m_rows{ map.size() }
    , m_cols{ map.empty() ? 0 : map.front().size() }
  {
    constexpr std::size_t minimumSize = 3;
    if (m_rows < minimumSize || m_cols < minimumSize) {
      throw std::invalid_argument("The valley is too small");
    }
    m_entrance = { .row = 0, .col = openingIn(map.front()) };
    m_exit = { .row = m_rows - 1, .col = openingIn(map.back()) };
  }

  [[nodiscard]] Position entrance() const { return m_entrance; }
  [[nodiscard]] Position exit() const { return m_exit; }

  // The minute at which you first reach trip.to, leaving trip.from at minute
  // trip.start.
  [[nodiscard]] std::size_t cross(const Trip& trip) const
  {
    const auto [from, to, start] = trip;
    std::vector<bool> reachable(m_rows * m_cols, false);
    reachable.at(index(from)) = true;
    for (std::size_t minute = start;; ++minute) {
      if (reachable.at(index(to))) {
        return minute;
      }
      std::vector<bool> next(reachable.size(), false);
      bool any = false;
      for (std::size_t row = 0; row < m_rows; ++row) {
        for (std::size_t col = 0; col < m_cols; ++col) {
          if (!reachable.at((row * m_cols) + col)) {
            continue;
          }
          for (const Offset& move : MOVES) {
            const Offset target{
              .row = static_cast<std::ptrdiff_t>(row) + move.row,
              .col = static_cast<std::ptrdiff_t>(col) + move.col,
            };
            if (isClear(target, minute + 1)) {
              next.at((static_cast<std::size_t>(target.row) * m_cols) +
                      static_cast<std::size_t>(target.col)) = true;
              any = true;
            }
          }
        }
      }
      if (!any) {
        throw std::runtime_error("The blizzards caught you");
      }
      reachable = std::move(next);
    }
  }

private:
  static std::size_t openingIn(const std::vector<Tile>& row)
  {
    const auto opening = std::ranges::find(row, Tile::Ground);
    if (opening == row.end()) {
      throw std::invalid_argument("No opening in the wall");
    }
    return static_cast<std::size_t>(std::distance(row.begin(), opening));
  }

  [[nodiscard]] std::size_t index(Position position) const
  {
    return (position.row * m_cols) + position.col;
  }

  // Whether the tile is ground without a blizzard at the minute. Each
  // blizzard moves on its own, so look back along each direction of travel
  // for one that started minute tiles away.
  [[nodiscard]] bool isClear(const Offset& target, std::size_t minute) const
  {
    const auto [row, col] = target;
    if (row < 0 || col < 0 || std::cmp_greater_equal(row, m_rows) ||
        std::cmp_greater_equal(col, m_cols)) {
      return false;
    }
    const auto r = static_cast<std::size_t>(row);
    const auto c = static_cast<std::size_t>(col);
    if (m_map.at(r).at(c) == Tile::Wall) {
      return false;
    }
    if (r == 0 || r == m_rows - 1) {
      return true;
    }
    // Inside the walls, rows 1..m_rows-2 and columns 1..m_cols-2.
    const std::size_t height = m_rows - 2;
    const std::size_t width = m_cols - 2;
    const std::size_t innerRow = r - 1;
    const std::size_t innerCol = c - 1;
    const auto tile = [this](std::size_t inRow, std::size_t inCol) {
      return m_map.at(inRow + 1).at(inCol + 1);
    };
    const std::size_t down = minute % height;
    const std::size_t across = minute % width;
    return tile(innerRow, (innerCol + width - across) % width) != Tile::Right &&
           tile(innerRow, (innerCol + across) % width) != Tile::Left &&
           tile((innerRow + height - down) % height, innerCol) != Tile::Down &&
           tile((innerRow + down) % height, innerCol) != Tile::Up;
  }

  Input m_map;
  std::size_t m_rows;
  std::size_t m_cols;
  Position m_entrance{};
  Position m_exit{};
};

}

Result
solve(const Input& input)
{
  const Valley valley{ input };
  const Position entrance = valley.entrance();
  const Position exit = valley.exit();
  // Blizzards never reach the openings, so arriving at one as early as
  // possible and waiting there is never worse.
  const std::size_t there =
    valley.cross({ .from = entrance, .to = exit, .start = 0 });
  const std::size_t back =
    valley.cross({ .from = exit, .to = entrance, .start = there });
  const std::size_t again =
    valley.cross({ .from = entrance, .to = exit, .start = back });
  return { .part1 = there, .part2 = again };
}

}
