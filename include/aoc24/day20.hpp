#ifndef AOC24_DAY20_HPP
#define AOC24_DAY20_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc24::day20 {

using Input = std::vector<std::string>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

struct Rules
{
  std::size_t maxDuration;
  std::size_t minSaved;
};

// The number of cheats that are short enough and save enough time.
std::size_t
countCheats(const Input& input, const Rules& rules);

Result
solve(const Input& input);

}

#endif
