#include "aoc23/day18.hpp"

#include <cstdint>
#include <cstdlib>
#include <string>

namespace aoc23::day18 {

namespace {

// The shoelace formula gives the area inside the line through the middle of the
// trench. By Pick's theorem, the rest of the trench adds half of its length and
// one more cube.
std::int64_t
findVolume(const Input& input)
{
  std::int64_t area = 0;
  std::int64_t length = 0;
  std::int64_t x = 0;
  for (const auto& step : input) {
    switch (step.direction) {
      using enum Direction;
      case Right:
        x += step.distance;
        break;
      case Left:
        x -= step.distance;
        break;
      case Down:
        area += x * step.distance;
        break;
      case Up:
        area -= x * step.distance;
        break;
    }
    length += step.distance;
  }
  return std::abs(area) + (length / 2) + 1;
}

// The last digit of the color is the direction, the ones before are the
// distance.
Input
decodeColors(const Input& input)
{
  constexpr int base = 16;
  Input decoded{};
  for (const auto& step : input) {
    const std::int64_t code = std::stoll(step.color, nullptr, base);
    decoded.push_back({
      .direction = static_cast<Direction>(code % base),
      .distance = code / base,
      .color = step.color,
    });
  }
  return decoded;
}

}

Result
solve(const Input& input)
{
  return {
    .part1 = findVolume(input),
    .part2 = findVolume(decodeColors(input)),
  };
}

}
