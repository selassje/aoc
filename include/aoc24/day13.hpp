#ifndef AOC24_DAY13_HPP
#define AOC24_DAY13_HPP

#include <cstdint>
#include <vector>

namespace aoc24::day13 {

struct Vector
{
  std::int64_t x;
  std::int64_t y;
};

struct Machine
{
  Vector buttonA;
  Vector buttonB;
  Vector prize;
};

using Input = std::vector<Machine>;

struct Result
{
  std::int64_t part1;
  std::int64_t part2;
};

Result
solve(const Input& input);

}

#endif
