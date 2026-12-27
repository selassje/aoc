#include "aoc23/day21.hpp"

#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace aoc23::day21 {

namespace {

struct Position
{
  std::size_t x;
  std::size_t y;
};

Position
findStart(const Input& input)
{
  for (std::size_t y = 0; y < input.size(); ++y) {
    const auto x = input.at(y).find('S');
    if (x != std::string::npos) {
      return { .x = x, .y = y };
    }
  }
  throw std::invalid_argument("No start position");
}

struct InfinitePosition
{
  std::int64_t x;
  std::int64_t y;
  auto operator<=>(const InfinitePosition&) const noexcept = default;
};

// The plots at the same distance from the start, sorted.
using Frontier = std::vector<InfinitePosition>;

struct Frontiers
{
  Frontier previous;
  Frontier current;
};

bool
isRock(const Input& input, const InfinitePosition& position)
{
  const auto size = static_cast<std::int64_t>(input.size());
  const auto wrap = [size](std::int64_t coordinate) {
    return static_cast<std::size_t>(((coordinate % size) + size) % size);
  };
  return input.at(wrap(position.y)).at(wrap(position.x)) == '#';
}

Frontier
findNextFrontier(const Input& input, const Frontiers& frontiers)
{
  Frontier neighbours{};
  for (const auto& [x, y] : frontiers.current) {
    for (const InfinitePosition& next : std::array{
           InfinitePosition{ .x = x, .y = y - 1 },
           InfinitePosition{ .x = x - 1, .y = y },
           InfinitePosition{ .x = x, .y = y + 1 },
           InfinitePosition{ .x = x + 1, .y = y },
         }) {
      if (!isRock(input, next)) {
        neighbours.push_back(next);
      }
    }
  }
  std::ranges::sort(neighbours);
  const auto duplicates = std::ranges::unique(neighbours);
  neighbours.erase(duplicates.begin(), duplicates.end());

  // All visited neighbours are one step closer to the start.
  Frontier next{};
  std::ranges::set_difference(
    neighbours, frontiers.previous, std::back_inserter(next));
  return next;
}

// The number of plots at every distance. Far enough from the start it grows by
// a constant for every further map, separately for each distance modulo the map
// size. Stops at the given number of steps, or earlier once that has been the
// case for a whole map.
std::vector<std::size_t>
findFrontierSizes(const Input& input, std::size_t steps)
{
  const auto mapSize = input.size();
  const auto start = findStart(input);
  Frontiers frontiers{};
  frontiers.current.push_back({
    .x = static_cast<std::int64_t>(start.x),
    .y = static_cast<std::int64_t>(start.y),
  });
  std::vector<std::size_t> sizes{ 1 };
  std::size_t steady = 0;
  while (sizes.size() <= steps && steady < mapSize) {
    Frontier next = findNextFrontier(input, frontiers);
    frontiers.previous = std::exchange(frontiers.current, std::move(next));
    sizes.push_back(frontiers.current.size());

    const auto last = sizes.size() - 1;
    const bool isSteady =
      last >= 2 * mapSize && sizes.at(last) + sizes.at(last - (2 * mapSize)) ==
                               2 * sizes.at(last - mapSize);
    steady = isSteady ? steady + 1 : 0;
  }
  return sizes;
}

}

// Going back and forth wastes any even number of steps, so a plot can be
// reached in exactly that many steps if its distance is not longer and has the
// same parity.
std::size_t
countReachable(const Input& input, std::size_t steps)
{
  struct Visit
  {
    Position position;
    std::size_t distance;
  };

  std::vector<std::vector<bool>> visited(
    input.size(), std::vector<bool>(input.front().size(), false));
  std::queue<Visit> queue{};
  const auto visit = [&](const Position& position, std::size_t distance) {
    const auto [x, y] = position;
    // Moving off the top or left edge wraps around to a huge coordinate.
    if (y >= input.size() || x >= input.at(y).size() ||
        input.at(y).at(x) == '#' || visited.at(y).at(x)) {
      return;
    }
    visited.at(y).at(x) = true;
    queue.push({ .position = position, .distance = distance });
  };

  std::size_t reachable = 0;
  visit(findStart(input), 0);
  while (!queue.empty()) {
    const Visit current = queue.front();
    queue.pop();
    const auto [x, y] = current.position;
    if (current.distance % 2 == steps % 2) {
      ++reachable;
    }
    if (current.distance == steps) {
      continue;
    }
    for (const Position& next : std::array{
           Position{ .x = x, .y = y - 1 },
           Position{ .x = x - 1, .y = y },
           Position{ .x = x, .y = y + 1 },
           Position{ .x = x + 1, .y = y },
         }) {
      visit(next, current.distance + 1);
    }
  }
  return reachable;
}

std::size_t
countReachableInfinite(const Input& input, std::size_t steps)
{
  const auto mapSize = input.size();
  auto sizes = findFrontierSizes(input, steps);

  // Two maps keep the parity of the steps, also for an odd map size. From the
  // base on, the count is a quadratic function of the number of periods.
  const auto period = 2 * mapSize;
  const auto isComplete = sizes.size() > steps;
  const auto periods = isComplete ? 0 : ((steps - sizes.size()) / period) + 1;
  const auto base = steps - (periods * period);
  while (!isComplete && sizes.size() <= base + (2 * period)) {
    sizes.push_back((2 * sizes.at(sizes.size() - mapSize)) -
                    sizes.at(sizes.size() - (2 * mapSize)));
  }

  auto counts = sizes;
  for (std::size_t i = 2; i < counts.size(); ++i) {
    counts.at(i) += counts.at(i - 2);
  }
  if (isComplete) {
    return counts.at(steps);
  }
  const auto first = counts.at(base + period) - counts.at(base);
  const auto second =
    counts.at(base + (2 * period)) - counts.at(base + period) - first;
  return counts.at(base) + (periods * first) +
         (periods * (periods - 1) / 2 * second);
}

Result
solve(const Input& input)
{
  constexpr std::size_t steps = 64;
  constexpr std::size_t infiniteSteps = 26501365;
  return {
    .part1 = countReachable(input, steps),
    .part2 = countReachableInfinite(input, infiniteSteps),
  };
}

}
