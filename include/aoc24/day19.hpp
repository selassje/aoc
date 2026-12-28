#ifndef AOC24_DAY19_HPP
#define AOC24_DAY19_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc24::day19 {

struct Input
{
  std::vector<std::string> patterns;
  std::vector<std::string> designs;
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
