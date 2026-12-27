#ifndef AOC23_DAY11_HPP
#define AOC23_DAY11_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc23::day11 {

using Input = std::vector<std::string>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

// Sum of the distances between all pairs of galaxies, with every empty row and
// column expanded to the given size.
std::size_t
sumDistances(const Input& input, std::size_t expansion);

Result
solve(const Input& input);

}

#endif
