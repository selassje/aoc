#include "aoc23/day17.hpp"

#include <compare>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>

namespace aoc23::day17 {

namespace {

// A crucible that has just finished a straight run and has to turn.
struct State
{
  std::size_t heatLoss;
  std::size_t x;
  std::size_t y;
  bool isHorizontal;
  auto operator<=>(const State&) const noexcept = default;
};

// How many blocks a crucible can move between two turns.
struct RunLimits
{
  std::size_t min;
  std::size_t max;
};

// Every edge of the search is a whole straight run, so only the axis of the
// last run has to be remembered, not its length.
std::size_t
findLeastHeatLoss(const Input& input, const RunLimits& limits)
{
  const auto height = input.size();
  const auto width = input.front().size();

  std::vector<std::size_t> best(width * height * 2,
                                std::numeric_limits<std::size_t>::max());
  const auto bestFor = [&](const State& state) -> std::size_t& {
    return best.at((((state.y * width) + state.x) * 2) +
                   (state.isHorizontal ? 1 : 0));
  };

  std::priority_queue<State, std::vector<State>, std::greater<>> queue{};
  for (const bool isHorizontal : { false, true }) {
    const State start{
      .heatLoss = 0,
      .x = 0,
      .y = 0,
      .isHorizontal = isHorizontal,
    };
    bestFor(start) = 0;
    queue.push(start);
  }

  while (!queue.empty()) {
    const State state = queue.top();
    queue.pop();
    if (state.x == width - 1 && state.y == height - 1) {
      return state.heatLoss;
    }
    if (state.heatLoss > bestFor(state)) {
      continue;
    }
    for (const bool isForward : { false, true }) {
      auto next = state;
      next.isHorizontal = !state.isHorizontal;
      auto& coordinate = next.isHorizontal ? next.x : next.y;
      const auto size = next.isHorizontal ? width : height;
      for (std::size_t run = 1; run <= limits.max; ++run) {
        if (isForward ? coordinate + 1 == size : coordinate == 0) {
          break;
        }
        coordinate = isForward ? coordinate + 1 : coordinate - 1;
        next.heatLoss += input.at(next.y).at(next.x);
        if (run >= limits.min && next.heatLoss < bestFor(next)) {
          bestFor(next) = next.heatLoss;
          queue.push(next);
        }
      }
    }
  }
  throw std::invalid_argument("The factory cannot be reached");
}

}

Result
solve(const Input& input)
{
  constexpr RunLimits crucible{ .min = 1, .max = 3 };
  constexpr RunLimits ultraCrucible{ .min = 4, .max = 10 };
  return {
    .part1 = findLeastHeatLoss(input, crucible),
    .part2 = findLeastHeatLoss(input, ultraCrucible),
  };
}

}
