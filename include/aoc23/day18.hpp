#ifndef AOC23_DAY18_HPP
#define AOC23_DAY18_HPP

#include <cstdint>
#include <string>
#include <vector>

namespace aoc23::day18 {

// In the order in which the colors encode the directions.
enum class Direction : std::uint8_t
{
  Right,
  Down,
  Left,
  Up,
};

struct Step
{
  Direction direction;
  std::int64_t distance;
  std::string color;
};

using Input = std::vector<Step>;

struct Result
{
  std::int64_t part1;
  std::int64_t part2;
};

Result
solve(const Input& input);

}

#endif
