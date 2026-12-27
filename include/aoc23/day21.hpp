#ifndef AOC23_DAY21_HPP
#define AOC23_DAY21_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc23::day21 {

using Input = std::vector<std::string>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

// The number of garden plots that can be reached in exactly the given number of
// steps.
std::size_t
countReachable(const Input& input, std::size_t steps);

// The same for a map that repeats infinitely in every direction.
std::size_t
countReachableInfinite(const Input& input, std::size_t steps);

Result
solve(const Input& input);

}

#endif
