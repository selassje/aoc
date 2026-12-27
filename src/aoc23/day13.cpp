#include "aoc23/day13.hpp"

#include <algorithm>
#include <cstddef>
#include <string>

namespace aoc23::day13 {

namespace {

Pattern
transpose(const Pattern& pattern)
{
  Pattern transposed(pattern.front().size());
  for (const auto& row : pattern) {
    for (std::size_t x = 0; x < row.size(); ++x) {
      transposed.at(x) += row.at(x);
    }
  }
  return transposed;
}

// The number of tiles that differ from their reflection across the line below
// the given number of rows.
std::size_t
countSmudges(const Pattern& pattern, std::size_t rowsAbove)
{
  const auto reflected = std::min(rowsAbove, pattern.size() - rowsAbove);
  std::size_t smudges = 0;
  for (std::size_t i = 0; i < reflected; ++i) {
    const auto& above = pattern.at(rowsAbove - 1 - i);
    const auto& below = pattern.at(rowsAbove + i);
    for (std::size_t x = 0; x < above.size(); ++x) {
      if (above.at(x) != below.at(x)) {
        ++smudges;
      }
    }
  }
  return smudges;
}

// The number of rows above the horizontal line of reflection with exactly the
// given number of smudges, or 0 if there is no such line.
std::size_t
findReflection(const Pattern& pattern, std::size_t smudges)
{
  for (std::size_t rowsAbove = 1; rowsAbove < pattern.size(); ++rowsAbove) {
    if (countSmudges(pattern, rowsAbove) == smudges) {
      return rowsAbove;
    }
  }
  return 0;
}

std::size_t
summarize(const Pattern& pattern, std::size_t smudges)
{
  constexpr std::size_t rowFactor = 100;
  const auto rowsAbove = findReflection(pattern, smudges);
  return rowsAbove > 0 ? rowFactor * rowsAbove
                       : findReflection(transpose(pattern), smudges);
}

}

Result
solve(const Input& input)
{
  std::size_t part1 = 0;
  std::size_t part2 = 0;
  for (const auto& pattern : input) {
    part1 += summarize(pattern, 0);
    part2 += summarize(pattern, 1);
  }
  return { .part1 = part1, .part2 = part2 };
}

}
