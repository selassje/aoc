#ifndef AOC23_DAY13_HPP
#define AOC23_DAY13_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc23::day13 {

using Pattern = std::vector<std::string>;
using Input = std::vector<Pattern>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

}

#endif
