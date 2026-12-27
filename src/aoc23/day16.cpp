#include "aoc23/day16.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace aoc23::day16 {

namespace {

enum class Direction : std::uint8_t
{
  Up,
  Left,
  Down,
  Right,
};

constexpr std::size_t DIRECTION_COUNT = 4;

// A beam about to enter the tile at the given position.
struct Beam
{
  std::size_t x;
  std::size_t y;
  Direction direction;
};

std::vector<Direction>
findNextDirections(char tile, Direction direction)
{
  using enum Direction;
  const bool isHorizontal = direction == Left || direction == Right;
  switch (tile) {
    case '/':
      switch (direction) {
        case Up:
          return { Right };
        case Left:
          return { Down };
        case Down:
          return { Left };
        case Right:
          return { Up };
      }
      break;
    case '\\':
      switch (direction) {
        case Up:
          return { Left };
        case Left:
          return { Up };
        case Down:
          return { Right };
        case Right:
          return { Down };
      }
      break;
    case '|':
      if (isHorizontal) {
        return { Up, Down };
      }
      break;
    case '-':
      if (!isHorizontal) {
        return { Left, Right };
      }
      break;
    default:
      break;
  }
  return { direction };
}

// Moving off the top or left edge wraps around, which is off the grid as well.
Beam
move(const Beam& beam, Direction direction)
{
  using enum Direction;
  auto [x, y, _] = beam;
  switch (direction) {
    case Up:
      --y;
      break;
    case Left:
      --x;
      break;
    case Down:
      ++y;
      break;
    case Right:
      ++x;
      break;
  }
  return { .x = x, .y = y, .direction = direction };
}

std::size_t
countEnergized(const Input& input, const Beam& start)
{
  using Seen = std::array<bool, DIRECTION_COUNT>;
  const auto height = input.size();
  const auto width = input.front().size();
  std::vector<Seen> seen(width * height, Seen{});

  std::vector<Beam> beams{ start };
  while (!beams.empty()) {
    const Beam beam = beams.back();
    beams.pop_back();
    if (beam.x >= width || beam.y >= height) {
      continue;
    }
    auto& isSeen = seen.at((beam.y * width) + beam.x)
                     .at(static_cast<std::size_t>(beam.direction));
    if (std::exchange(isSeen, true)) {
      continue;
    }
    for (const auto direction :
         findNextDirections(input.at(beam.y).at(beam.x), beam.direction)) {
      beams.push_back(move(beam, direction));
    }
  }

  return static_cast<std::size_t>(
    std::ranges::count_if(seen, [](const Seen& directions) {
      return std::ranges::contains(directions, true);
    }));
}

std::size_t
findMaxEnergized(const Input& input)
{
  using enum Direction;
  const auto height = input.size();
  const auto width = input.front().size();
  std::size_t max = 0;
  const auto tryStart = [&](const Beam& start) {
    max = std::max(max, countEnergized(input, start));
  };
  for (std::size_t x = 0; x < width; ++x) {
    tryStart({ .x = x, .y = 0, .direction = Down });
    tryStart({ .x = x, .y = height - 1, .direction = Up });
  }
  for (std::size_t y = 0; y < height; ++y) {
    tryStart({ .x = 0, .y = y, .direction = Right });
    tryStart({ .x = width - 1, .y = y, .direction = Left });
  }
  return max;
}

}

Result
solve(const Input& input)
{
  const auto part1 =
    countEnergized(input, { .x = 0, .y = 0, .direction = Direction::Right });
  return { .part1 = part1, .part2 = findMaxEnergized(input) };
}

}
