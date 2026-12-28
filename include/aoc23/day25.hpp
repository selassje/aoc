#ifndef AOC23_DAY25_HPP
#define AOC23_DAY25_HPP

#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace aoc23::day25 {

// The components that are listed for every component.
using Input = std::map<std::string, std::vector<std::string>>;

struct Result
{
  std::size_t part1;
};

Result
solve(const Input& input);

}

#endif
