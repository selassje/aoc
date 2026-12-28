#ifndef AOC24_DAY21_HPP
#define AOC24_DAY21_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc24::day21 {

using Input = std::vector<std::string>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

// The fewest buttons to press to type the code, with the given number of robots
// that type on directional keypads.
std::size_t
countPresses(const std::string& code, std::size_t robots);

Result
solve(const Input& input);

}

#endif
