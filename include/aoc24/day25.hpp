#ifndef AOC24_DAY25_HPP
#define AOC24_DAY25_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace aoc24::day25 {

// The rows of a lock or a key.
using Schematic = std::vector<std::string>;
using Input = std::vector<Schematic>;

struct Result
{
  std::size_t part1;
};

Result
solve(const Input& input);

}

#endif
