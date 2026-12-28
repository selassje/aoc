#ifndef AOC24_DAY22_HPP
#define AOC24_DAY22_HPP

#include <cstdint>
#include <vector>

namespace aoc24::day22 {

// The initial secret numbers of all buyers.
using Input = std::vector<std::uint64_t>;

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

std::uint64_t
findNextSecret(std::uint64_t secret);

Result
solve(const Input& input);

}

#endif
