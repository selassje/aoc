#ifndef AOC23_DAY22_HPP
#define AOC23_DAY22_HPP

#include <cstddef>
#include <vector>

namespace aoc23::day22 {

struct Position
{
  std::size_t x;
  std::size_t y;
  std::size_t z;
};

// Both ends are included, and no coordinate of the first one is larger.
struct Brick
{
  Position first;
  Position last;
};

using Input = std::vector<Brick>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

}

#endif
