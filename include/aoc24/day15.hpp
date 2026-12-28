#ifndef AOC24_DAY15_HPP
#define AOC24_DAY15_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc24::day15 {

struct Input
{
  std::vector<std::string> warehouse;
  std::string moves;
};

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

}

#endif
