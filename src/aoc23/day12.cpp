#include "aoc23/day12.hpp"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace aoc23::day12 {

namespace {

constexpr char OPERATIONAL = '.';
constexpr char DAMAGED = '#';
constexpr char UNKNOWN = '?';

std::size_t
countArrangements(const Row& row)
{
  // The extra operational spring lets every group, including the first one, be
  // placed together with the separator in front of it.
  const std::string springs = OPERATIONAL + row.springs;

  // For every prefix, the number of springs at its end that can all be damaged.
  std::vector<std::size_t> damageable(springs.size() + 1, 0);
  // For every prefix, the number of ways to fit the groups placed so far.
  std::vector<std::size_t> ways(springs.size() + 1, 0);
  ways.at(0) = 1;
  for (std::size_t i = 0; i < springs.size(); ++i) {
    if (springs.at(i) != OPERATIONAL) {
      damageable.at(i + 1) = damageable.at(i) + 1;
    }
    if (springs.at(i) != DAMAGED) {
      ways.at(i + 1) = ways.at(i);
    }
  }

  for (const auto group : row.groups) {
    std::vector<std::size_t> next(springs.size() + 1, 0);
    for (std::size_t end = 1; end <= springs.size(); ++end) {
      if (springs.at(end - 1) != DAMAGED) {
        next.at(end) = next.at(end - 1);
      }
      if (damageable.at(end) >= group) {
        const auto separator = end - group - 1;
        if (springs.at(separator) != DAMAGED) {
          next.at(end) += ways.at(separator);
        }
      }
    }
    ways = std::move(next);
  }
  return ways.back();
}

Row
unfold(const Row& row)
{
  constexpr std::size_t copies = 5;
  Row unfolded = row;
  for (std::size_t i = 1; i < copies; ++i) {
    unfolded.springs += UNKNOWN + row.springs;
    unfolded.groups.insert(
      unfolded.groups.end(), row.groups.begin(), row.groups.end());
  }
  return unfolded;
}

}

Result
solve(const Input& input)
{
  std::size_t part1 = 0;
  std::size_t part2 = 0;
  for (const auto& row : input) {
    part1 += countArrangements(row);
    part2 += countArrangements(unfold(row));
  }
  return { .part1 = part1, .part2 = part2 };
}

}
