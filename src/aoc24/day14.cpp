#include "aoc24/day14.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <ranges>
#include <stdexcept>

namespace aoc24::day14 {

namespace {

using Axis = std::int64_t Vector::*;

// The robot's coordinate along the axis, after teleporting at the walls.
std::int64_t
move(const Robot& robot, const Vector& space, Axis axis, std::int64_t seconds)
{
  const auto size = space.*axis;
  const auto coordinate =
    (robot.position.*axis + (robot.velocity.*axis * seconds)) % size;
  return coordinate < 0 ? coordinate + size : coordinate;
}

// The time when the robots are closest together along the axis. Their
// coordinates repeat after as many seconds as there are tiles.
std::int64_t
findClosestTime(const Input& input, const Vector& space, Axis axis)
{
  const auto findSpread = [&](const std::int64_t seconds) {
    // The variance, multiplied by the square of the number of robots.
    std::int64_t sum = 0;
    std::int64_t squares = 0;
    for (const auto& robot : input) {
      const auto coordinate = move(robot, space, axis, seconds);
      sum += coordinate;
      squares += coordinate * coordinate;
    }
    return (std::ssize(input) * squares) - (sum * sum);
  };
  return std::ranges::min(
    std::views::iota(std::int64_t{ 0 }, space.*axis), {}, findSpread);
}

// The robots form a picture when they are close together along both axes.
std::size_t
findPicture(const Input& input, const Vector& space)
{
  const auto timeX = findClosestTime(input, space, &Vector::x);
  const auto timeY = findClosestTime(input, space, &Vector::y);
  for (auto time = timeX; time < space.x * space.y; time += space.x) {
    if (time % space.y == timeY) {
      return static_cast<std::size_t>(time);
    }
  }
  throw std::invalid_argument("The robots never form a picture");
}

}

std::size_t
findSafetyFactor(const Input& input, const Vector& space)
{
  constexpr std::int64_t seconds = 100;
  const Vector middle{ .x = space.x / 2, .y = space.y / 2 };
  std::array<std::size_t, 4> quadrants{};
  for (const auto& robot : input) {
    const auto x = move(robot, space, &Vector::x, seconds);
    const auto y = move(robot, space, &Vector::y, seconds);
    if (x != middle.x && y != middle.y) {
      const std::size_t right = x > middle.x ? 1 : 0;
      const std::size_t bottom = y > middle.y ? 2 : 0;
      ++quadrants.at(right + bottom);
    }
  }
  return quadrants.at(0) * quadrants.at(1) * quadrants.at(2) * quadrants.at(3);
}

Result
solve(const Input& input)
{
  constexpr Vector space{ .x = 101, .y = 103 };
  return {
    .part1 = findSafetyFactor(input, space),
    .part2 = findPicture(input, space),
  };
}

}
