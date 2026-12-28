#ifndef AOC24_DAY18_HPP
#define AOC24_DAY18_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc24::day18 {

struct Position
{
  std::size_t x;
  std::size_t y;
};

// The positions of the falling bytes.
using Input = std::vector<Position>;

struct Memory
{
  std::size_t size;
  // The number of bytes that fall before looking for the exit.
  std::size_t fallen;
};

constexpr Memory MEMORY{ .size = 71, .fallen = 1024 };

struct Result
{
  std::size_t part1;
  std::string part2;
};

Result
solve(const Input& input, const Memory& memory);

}

#endif
