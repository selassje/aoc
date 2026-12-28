#ifndef AOC24_DAY23_HPP
#define AOC24_DAY23_HPP

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace aoc24::day23 {

using Input = std::vector<std::pair<std::string, std::string>>;

struct Result
{
  std::size_t part1;
  std::string part2;
};

Result
solve(const Input& input);

}

#endif
