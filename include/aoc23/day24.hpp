#ifndef AOC23_DAY24_HPP
#define AOC23_DAY24_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

namespace aoc23::day24 {

struct Vector
{
  std::int64_t x;
  std::int64_t y;
  std::int64_t z;
};

struct Hailstone
{
  Vector position;
  Vector velocity;
};

using Input = std::vector<Hailstone>;

// The smallest and the largest coordinate, for both x and y.
struct TestArea
{
  double min;
  double max;
};

struct Result
{
  std::size_t part1;
  std::int64_t part2;
};

// The number of pairs of hailstones whose future paths cross inside of the test
// area, ignoring the z axis.
std::size_t
countCrossings(const Input& input, const TestArea& area);

Result
solve(const Input& input);

}

#endif
