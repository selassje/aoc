#ifndef AOC23_DAY15_HPP
#define AOC23_DAY15_HPP

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace aoc23::day15 {

using Input = std::vector<std::string>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

std::size_t
hash(std::string_view text);

Result
solve(const Input& input);

}

#endif
