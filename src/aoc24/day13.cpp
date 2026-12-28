#include "aoc24/day13.hpp"

#include <cstdint>
#include <stdexcept>

namespace aoc24::day13 {

namespace {

// The tokens needed to win the prize, or 0 if it cannot be won. The buttons
// move the claw in different directions, so there is at most one way to win.
std::int64_t
countTokens(const Machine& machine)
{
  const auto& [a, b, prize] = machine;
  const auto cross = [](const Vector& lhs, const Vector& rhs) {
    return (lhs.x * rhs.y) - (lhs.y * rhs.x);
  };
  // Cramer's rule for pressesA * a + pressesB * b = prize.
  const auto determinant = cross(a, b);
  if (determinant == 0) {
    throw std::invalid_argument("The buttons move in the same direction");
  }
  const auto scaledA = cross(prize, b);
  const auto scaledB = cross(a, prize);
  if (scaledA % determinant != 0 || scaledB % determinant != 0) {
    return 0;
  }
  const auto pressesA = scaledA / determinant;
  const auto pressesB = scaledB / determinant;
  if (pressesA < 0 || pressesB < 0) {
    return 0;
  }
  constexpr std::int64_t costA = 3;
  return (costA * pressesA) + pressesB;
}

Machine
correctPrize(Machine machine)
{
  constexpr std::int64_t correction = 10'000'000'000'000;
  machine.prize.x += correction;
  machine.prize.y += correction;
  return machine;
}

}

Result
solve(const Input& input)
{
  std::int64_t part1 = 0;
  std::int64_t part2 = 0;
  for (const auto& machine : input) {
    part1 += countTokens(machine);
    part2 += countTokens(correctPrize(machine));
  }
  return { .part1 = part1, .part2 = part2 };
}

}
