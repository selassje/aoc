#ifndef AOC24_DAY14_HPP
#define AOC24_DAY14_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

namespace aoc24::day14 {

struct Vector
{
  std::int64_t x;
  std::int64_t y;
};

struct Robot
{
  Vector position;
  Vector velocity;
};

using Input = std::vector<Robot>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

// The safety factor after 100 seconds in a space of the given size.
std::size_t
findSafetyFactor(const Input& input, const Vector& space);

Result
solve(const Input& input);

}

#endif
