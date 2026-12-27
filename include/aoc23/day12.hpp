#ifndef AOC23_DAY12_HPP
#define AOC23_DAY12_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc23::day12 {

struct Row
{
  std::string springs;
  std::vector<std::size_t> groups;
};

using Input = std::vector<Row>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

}

#endif
