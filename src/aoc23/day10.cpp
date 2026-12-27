#include "aoc23/day10.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace aoc23::day10 {

namespace {

struct Position
{
  std::size_t x;
  std::size_t y;
  bool operator==(const Position&) const noexcept = default;
};

using Connections = std::pair<Position, Position>;

Position
findStart(const Input& input)
{
  for (std::size_t y = 0; y < input.size(); ++y) {
    for (std::size_t x = 0; x < input.at(y).size(); ++x) {
      if (input.at(y).at(x) == PipeType::Start) {
        return { .x = x, .y = y };
      }
    }
  }
  throw std::invalid_argument("No start position");
}

// The tiles a pipe opens to, or nothing if it is not a pipe or leads off the
// grid.
std::optional<Connections>
findConnections(const Input& input, const Position& position)
{
  const auto [x, y] = position;
  const bool north = y > 0;
  const bool south = y + 1 < input.size();
  const bool west = x > 0;
  const bool east = x + 1 < input.at(y).size();

  const Position toNorth{ .x = x, .y = y - 1 };
  const Position toSouth{ .x = x, .y = y + 1 };
  const Position toWest{ .x = x - 1, .y = y };
  const Position toEast{ .x = x + 1, .y = y };

  const auto connect = [](bool valid,
                          const Position& first,
                          const Position& second) {
    return valid ? std::optional{ Connections{ first, second } } : std::nullopt;
  };

  switch (input.at(y).at(x)) {
    using enum PipeType;
    case NorthSouth:
      return connect(north && south, toNorth, toSouth);
    case EastWest:
      return connect(east && west, toEast, toWest);
    case NorthEast:
      return connect(north && east, toNorth, toEast);
    case NorthWest:
      return connect(north && west, toNorth, toWest);
    case SouthWest:
      return connect(south && west, toSouth, toWest);
    case SouthEast:
      return connect(south && east, toSouth, toEast);
    case Ground:
    case Start:
      break;
  }
  return std::nullopt;
}

void
setStartPipeType(Input& input, const Position& start)
{
  const auto connectsToStart = [&](const Position& position) {
    const auto connections = findConnections(input, position);
    return connections &&
           (connections->first == start || connections->second == start);
  };

  using enum PipeType;
  for (const auto pipeType : std::array{
         NorthSouth,
         EastWest,
         NorthEast,
         NorthWest,
         SouthWest,
         SouthEast,
       }) {
    input.at(start.y).at(start.x) = pipeType;
    const auto connections = findConnections(input, start);
    if (connections && connectsToStart(connections->first) &&
        connectsToStart(connections->second)) {
      return;
    }
  }
  throw std::invalid_argument("Start is not part of a loop");
}

std::vector<Position>
findLoop(Input& input)
{
  const auto start = findStart(input);
  setStartPipeType(input, start);

  std::vector<Position> loop{ start };
  auto previous = start;
  while (true) {
    const auto current = loop.back();
    const auto connections = findConnections(input, current);
    if (!connections) {
      throw std::invalid_argument("Broken loop");
    }
    const auto next =
      connections->first == previous ? connections->second : connections->first;
    if (next == start) {
      return loop;
    }
    previous = current;
    loop.push_back(next);
  }
}

// Shoelace formula gives the area of the loop, and Pick's theorem turns it into
// the number of tiles strictly inside.
std::size_t
countEnclosedTiles(const std::vector<Position>& loop)
{
  std::int64_t doubleArea = 0;
  for (std::size_t i = 0; i < loop.size(); ++i) {
    const auto& current = loop.at(i);
    const auto& next = loop.at((i + 1) % loop.size());
    doubleArea += static_cast<std::int64_t>(current.x * next.y) -
                  static_cast<std::int64_t>(next.x * current.y);
  }
  const auto absDoubleArea = static_cast<std::size_t>(std::abs(doubleArea));
  return (absDoubleArea + 2 - loop.size()) / 2;
}

}

Result
solve(const Input& input)
{
  auto pipes = input;
  const auto loop = findLoop(pipes);
  const std::size_t part1 = loop.size() / 2;
  const std::size_t part2 = countEnclosedTiles(loop);

  return { .part1 = part1, .part2 = part2 };
}

}
