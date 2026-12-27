#ifndef AOC23_DAY17_HPP
#define AOC23_DAY17_HPP

#include <cstddef>
#include <vector>

namespace aoc23::day17 {

using Input = std::vector<std::vector<std::size_t>>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

}

#endif
