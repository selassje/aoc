#include "aoc24/day19.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace aoc24::day19 {

namespace {

std::size_t
countWays(const std::string& design, const std::vector<std::string>& patterns)
{
  // The number of ways to display the first stripes, for every length.
  std::vector<std::size_t> ways(design.size() + 1);
  ways.at(0) = 1;
  for (std::size_t length = 0; length < design.size(); ++length) {
    if (ways.at(length) == 0) {
      continue;
    }
    const auto remaining = std::string_view{ design }.substr(length);
    for (const auto& pattern : patterns) {
      if (remaining.starts_with(pattern)) {
        ways.at(length + pattern.size()) += ways.at(length);
      }
    }
  }
  return ways.back();
}

}

Result
solve(const Input& input)
{
  Result result{};
  for (const auto& design : input.designs) {
    const auto ways = countWays(design, input.patterns);
    result.part1 += ways > 0 ? 1 : 0;
    result.part2 += ways;
  }
  return result;
}

}
