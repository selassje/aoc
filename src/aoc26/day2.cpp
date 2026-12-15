module aoc26.day2;

import std;

using aoc26::day2::Input;
using aoc26::day2::Result;

namespace {

constexpr std::string_view WAYPOINT_ORDER = "roygbv";
constexpr std::uint64_t WAYPOINT_COUNT = 6;

std::uint64_t
colorIndex(char color)
{
  return WAYPOINT_ORDER.find(color);
}

std::uint64_t
distance(std::uint64_t current, std::uint64_t target)
{
  const auto diff = (target + WAYPOINT_COUNT - current) % WAYPOINT_COUNT;
  return diff == 0 ? WAYPOINT_COUNT : diff;
}

std::uint64_t
solvePart1(const Input& input)
{
  std::uint64_t current = colorIndex('r');
  std::uint64_t total = 0;

  for (const auto instruction : input) {
    const auto target = colorIndex(instruction);
    total += distance(current, target);
    current = target;
  }
  return total;
}

std::uint64_t
solvePart2(const Input& input)
{
  std::array<std::uint64_t, WAYPOINT_COUNT> remaining{};
  for (const auto instruction : input) {
    ++remaining.at(colorIndex(instruction));
  }

  std::uint64_t current = colorIndex('r');
  std::uint64_t total = 0;

  for (auto instructionCount = input.size(); instructionCount > 0;
       --instructionCount) {
    std::uint64_t bestTarget = 0;
    std::uint64_t bestDistance = 0;
    for (std::uint64_t target = 0; target < WAYPOINT_COUNT; ++target) {
      if (remaining.at(target) == 0) {
        continue;
      }
      const auto candidateDistance = distance(current, target);
      if (candidateDistance > bestDistance) {
        bestDistance = candidateDistance;
        bestTarget = target;
      }
    }
    total += bestDistance;
    --remaining.at(bestTarget);
    current = bestTarget;
  }
  return total;
}

}

namespace aoc26::day2 {

Result
solve(const Input& input)
{
  return { solvePart1(input), solvePart2(input) };
}

}
