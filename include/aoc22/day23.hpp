#ifndef AOC22_DAY23_HPP
#define AOC22_DAY23_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

namespace aoc22::day23 {

// Row grows to the south, column to the east.
struct Elf
{
  std::int32_t row;
  std::int32_t col;
};

using Input = std::vector<Elf>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

};

#endif
