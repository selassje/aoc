#ifndef AOC22_DAY25_HPP
#define AOC22_DAY25_HPP

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace aoc22::day25 {

// SNAFU numbers: base 5 with digits 2, 1, 0, - (-1) and = (-2).
using Input = std::vector<std::string>;

std::int64_t
fromSnafu(std::string_view snafu);

std::string
toSnafu(std::int64_t number);

struct Result
{
  std::string part1;
};

Result
solve(const Input& input);

};

#endif
