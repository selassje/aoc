#include "aoc23/day23.hpp"

#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace aoc23::day23 {

namespace {

struct Position
{
  std::size_t x;
  std::size_t y;
  auto operator<=>(const Position&) const noexcept = default;
};

using Positions = std::vector<Position>;

// Moving off the top or left edge wraps around to a huge coordinate, which is
// off the map as well.
bool
isTrail(const Input& input, const Position& position)
{
  return position.y < input.size() &&
         position.x < input.at(position.y).size() &&
         input.at(position.y).at(position.x) != '#';
}

// The tiles that can be stepped onto next.
Positions
findNextTiles(const Input& input, const Position& position)
{
  const auto [x, y] = position;
  const Position up{ .x = x, .y = y - 1 };
  const Position left{ .x = x - 1, .y = y };
  const Position down{ .x = x, .y = y + 1 };
  const Position right{ .x = x + 1, .y = y };
  Positions tiles{};
  switch (input.at(y).at(x)) {
    case '^':
      tiles.push_back(up);
      break;
    case '<':
      tiles.push_back(left);
      break;
    case 'v':
      tiles.push_back(down);
      break;
    case '>':
      tiles.push_back(right);
      break;
    default:
      std::ranges::copy_if(
        std::array{ up, left, down, right },
        std::back_inserter(tiles),
        [&](const Position& tile) { return isTrail(input, tile); });
      break;
  }
  return tiles;
}

struct Trail
{
  std::size_t target;
  std::size_t length;
};

// The trails that lead from every junction to the next ones. The first junction
// is the start and the last one is the goal.
using Trails = std::vector<std::vector<Trail>>;

Trails
findTrails(const Input& input)
{
  Positions junctions{};
  for (std::size_t y = 0; y < input.size(); ++y) {
    for (std::size_t x = 0; x < input.at(y).size(); ++x) {
      const Position position{ .x = x, .y = y };
      if (isTrail(input, position) &&
          (y == 0 || y == input.size() - 1 ||
           findNextTiles(input, position).size() > 2)) {
        junctions.push_back(position);
      }
    }
  }
  std::map<Position, std::size_t> indices{};
  for (std::size_t i = 0; i < junctions.size(); ++i) {
    indices[junctions.at(i)] = i;
  }

  Trails trails(junctions.size());
  for (std::size_t i = 0; i < junctions.size(); ++i) {
    for (const auto& first : findNextTiles(input, junctions.at(i))) {
      Position previous = junctions.at(i);
      Position current = first;
      std::size_t length = 1;
      bool isBlocked = false;
      while (!isBlocked && !indices.contains(current)) {
        // Going up a slope leaves only the way back.
        auto next = findNextTiles(input, current);
        std::erase_if(next,
                      [&](const Position& tile) { return tile == previous; });
        isBlocked = next.empty();
        if (!isBlocked) {
          previous = std::exchange(current, next.front());
          ++length;
        }
      }
      if (!isBlocked) {
        trails.at(i).push_back(
          { .target = indices.at(current), .length = length });
      }
    }
  }
  return trails;
}

std::size_t
findLongestHike(Trails trails)
{
  constexpr std::size_t maxJunctions = 64;
  if (trails.size() > maxJunctions) {
    throw std::invalid_argument("Too many junctions");
  }
  struct Hike
  {
    std::size_t junction;
    std::size_t length;
    // One bit for every junction.
    std::uint64_t visited;
  };

  // Only one trail leads to the goal, so a hike cannot pass it by.
  const auto goal = trails.size() - 1;
  for (auto& next : trails) {
    if (std::ranges::contains(next, goal, &Trail::target)) {
      std::erase_if(next,
                    [&](const Trail& trail) { return trail.target != goal; });
    }
  }

  std::size_t longest = 0;
  std::vector<Hike> hikes{ { .junction = 0, .length = 0, .visited = 1 } };
  while (!hikes.empty()) {
    const Hike hike = hikes.back();
    hikes.pop_back();
    if (hike.junction == goal) {
      longest = std::max(longest, hike.length);
      continue;
    }
    for (const auto& trail : trails.at(hike.junction)) {
      const auto bit = std::uint64_t{ 1 } << trail.target;
      if ((hike.visited & bit) == 0) {
        hikes.push_back({
          .junction = trail.target,
          .length = hike.length + trail.length,
          .visited = hike.visited | bit,
        });
      }
    }
  }
  return longest;
}

Input
removeSlopes(Input input)
{
  for (auto& row : input) {
    std::ranges::replace_if(
      row, [](const char tile) { return tile != '#'; }, '.');
  }
  return input;
}

}

Result
solve(const Input& input)
{
  return {
    .part1 = findLongestHike(findTrails(input)),
    .part2 = findLongestHike(findTrails(removeSlopes(input))),
  };
}

}
