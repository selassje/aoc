#ifndef AOC24_DAY16_HPP
#define AOC24_DAY16_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc24::day16 {

using Input = std::vector<std::string>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

}

#endif
