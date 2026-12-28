#include "aoc24/day18.hpp"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <queue>
#include <ranges>
#include <stdexcept>
#include <string>
#include <vector>

namespace aoc24::day18 {

namespace {

// The lowest number of steps to the exit, by breadth-first search.
std::optional<std::size_t>
countSteps(const Input& input, const Memory& memory)
{
  const auto [size, fallen] = memory;
  // Positions that are corrupted or already visited.
  std::vector<std::vector<bool>> blocked(size, std::vector<bool>(size));
  for (const auto& [x, y] : input | std::views::take(fallen)) {
    blocked.at(y).at(x) = true;
  }

  std::queue<Position> queue{};
  const auto visit = [&](const Position& position) {
    const auto& [x, y] = position;
    if (x < size && y < size && !blocked.at(y).at(x)) {
      blocked.at(y).at(x) = true;
      queue.push(position);
    }
  };
  visit({ .x = 0, .y = 0 });
  for (std::size_t steps = 0; !queue.empty(); ++steps) {
    for (auto count = queue.size(); count > 0; --count) {
      const Position position = queue.front();
      queue.pop();
      const auto& [x, y] = position;
      if (x + 1 == size && y + 1 == size) {
        return steps;
      }
      visit({ .x = x + 1, .y = y });
      visit({ .x = x, .y = y + 1 });
      if (x > 0) {
        visit({ .x = x - 1, .y = y });
      }
      if (y > 0) {
        visit({ .x = x, .y = y - 1 });
      }
    }
  }
  return std::nullopt;
}

// The first byte that cuts off the exit, by binary search. More bytes never
// open a new path.
Position
findBlockingByte(const Input& input, const Memory& memory)
{
  const auto counts = std::views::iota(memory.fallen, input.size() + 1);
  const auto blocking =
    std::ranges::partition_point(counts, [&](const std::size_t fallen) {
      return countSteps(input, { .size = memory.size, .fallen = fallen })
        .has_value();
    });
  if (blocking == counts.end()) {
    throw std::invalid_argument("The exit is never cut off");
  }
  return input.at(*blocking - 1);
}

}

Result
solve(const Input& input, const Memory& memory)
{
  const auto steps = countSteps(input, memory);
  if (!steps) {
    throw std::invalid_argument("The exit cannot be reached");
  }
  const auto [x, y] = findBlockingByte(input, memory);
  return {
    .part1 = *steps,
    .part2 = std::to_string(x) + "," + std::to_string(y),
  };
}

}
