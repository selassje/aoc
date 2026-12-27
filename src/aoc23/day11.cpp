#include "aoc23/day11.hpp"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <vector>

namespace aoc23::day11 {

namespace {

using Counts = std::vector<std::size_t>;

// Stepping onto a line is part of the path of every pair with one galaxy before
// that line and the other one on it or after it.
std::size_t
sumAxisDistances(const Counts& galaxiesPerLine, std::size_t expansion)
{
  const auto galaxies =
    std::ranges::fold_left(galaxiesPerLine, std::size_t{ 0 }, std::plus{});
  std::size_t sum = 0;
  std::size_t before = 0;
  for (const auto count : galaxiesPerLine) {
    const std::size_t size = count == 0 ? expansion : 1;
    sum += size * before * (galaxies - before);
    before += count;
  }
  return sum;
}

}

std::size_t
sumDistances(const Input& input, std::size_t expansion)
{
  if (input.empty()) {
    return 0;
  }
  Counts rows(input.size(), 0);
  Counts columns(input.front().size(), 0);
  for (std::size_t y = 0; y < input.size(); ++y) {
    for (std::size_t x = 0; x < input.at(y).size(); ++x) {
      if (input.at(y).at(x) == '#') {
        ++rows.at(y);
        ++columns.at(x);
      }
    }
  }
  return sumAxisDistances(rows, expansion) +
         sumAxisDistances(columns, expansion);
}

Result
solve(const Input& input)
{
  constexpr std::size_t youngExpansion = 2;
  constexpr std::size_t oldExpansion = 1'000'000;
  return {
    .part1 = sumDistances(input, youngExpansion),
    .part2 = sumDistances(input, oldExpansion),
  };
}

}
