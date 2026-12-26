#ifndef AOC22_DAY20_HPP
#define AOC22_DAY20_HPP

#include <cstdint>
#include <vector>

namespace aoc22::day20 {

using Input = std::vector<std::int64_t>;

struct Result
{
  std::int64_t part1;
  std::int64_t part2;
};

Result
solve(const Input& input);

};

#endif
