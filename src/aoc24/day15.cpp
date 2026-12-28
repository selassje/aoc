#include "aoc24/day15.hpp"

#include <algorithm>
#include <cstddef>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace aoc24::day15 {

namespace {

constexpr char ROBOT = '@';
constexpr char BOX = 'O';
constexpr char BOX_LEFT = '[';
constexpr char BOX_RIGHT = ']';
constexpr char WALL = '#';
constexpr char EMPTY = '.';

using Warehouse = std::vector<std::string>;

struct Position
{
  std::size_t row;
  std::size_t column;

  bool operator==(const Position&) const = default;
};

// The warehouse is surrounded by walls, so this never leaves the map.
Position
step(const Position& position, char move)
{
  const auto [row, column] = position;
  switch (move) {
    case '^':
      return { .row = row - 1, .column = column };
    case 'v':
      return { .row = row + 1, .column = column };
    case '<':
      return { .row = row, .column = column - 1 };
    case '>':
      return { .row = row, .column = column + 1 };
    default:
      throw std::invalid_argument("Unknown move");
  }
}

Position
findRobot(const Warehouse& warehouse)
{
  for (std::size_t row = 0; row < warehouse.size(); ++row) {
    const auto column = warehouse.at(row).find(ROBOT);
    if (column != std::string::npos) {
      return { .row = row, .column = column };
    }
  }
  throw std::invalid_argument("No robot in the warehouse");
}

// The tiles that the robot moves, starting with its own. Every tile comes after
// the one that pushes it. Empty if there is a wall in the way.
std::vector<Position>
findPushed(const Warehouse& warehouse, const Position& robot, char move)
{
  std::vector<Position> pushed{ robot };
  const auto push = [&](const Position& position) {
    const auto isKnown = std::ranges::any_of(
      pushed, [&](const Position& other) { return other == position; });
    if (!isKnown) {
      pushed.push_back(position);
    }
  };
  // The list grows while it is processed.
  std::size_t index = 0;
  while (index < pushed.size()) {
    const auto next = step(pushed.at(index), move);
    ++index;
    const auto tile = warehouse.at(next.row).at(next.column);
    if (tile == WALL) {
      pushed.clear();
      break;
    }
    if (tile == BOX || tile == BOX_LEFT || tile == BOX_RIGHT) {
      push(next);
    }
    // Both halves of a wide box move together.
    if (tile == BOX_LEFT) {
      push(step(next, '>'));
    } else if (tile == BOX_RIGHT) {
      push(step(next, '<'));
    }
  }
  return pushed;
}

void
moveRobot(Warehouse& warehouse, const std::string& moves)
{
  const auto tileAt = [&](const Position& position) -> char& {
    return warehouse.at(position.row).at(position.column);
  };
  auto robot = findRobot(warehouse);
  for (const auto move : moves) {
    const auto pushed = findPushed(warehouse, robot, move);
    // The tiles furthest away make room for the ones that push them.
    for (const auto& position : pushed | std::views::reverse) {
      std::swap(tileAt(position), tileAt(step(position, move)));
    }
    if (!pushed.empty()) {
      robot = step(robot, move);
    }
  }
}

Warehouse
widen(const Warehouse& warehouse)
{
  Warehouse wide{};
  for (const auto& tiles : warehouse) {
    std::string wideTiles{};
    for (const auto tile : tiles) {
      if (tile == BOX) {
        wideTiles += { BOX_LEFT, BOX_RIGHT };
      } else {
        wideTiles += { tile, tile == ROBOT ? EMPTY : tile };
      }
    }
    wide.push_back(wideTiles);
  }
  return wide;
}

std::size_t
sumCoordinates(const Warehouse& warehouse)
{
  constexpr std::size_t rowFactor = 100;
  std::size_t sum = 0;
  for (std::size_t row = 0; row < warehouse.size(); ++row) {
    const auto& tiles = warehouse.at(row);
    for (std::size_t column = 0; column < tiles.size(); ++column) {
      const auto tile = tiles.at(column);
      if (tile == BOX || tile == BOX_LEFT) {
        sum += (rowFactor * row) + column;
      }
    }
  }
  return sum;
}

}

Result
solve(const Input& input)
{
  const auto findSum = [&](Warehouse warehouse) {
    moveRobot(warehouse, input.moves);
    return sumCoordinates(warehouse);
  };
  return {
    .part1 = findSum(input.warehouse),
    .part2 = findSum(widen(input.warehouse)),
  };
}

}
