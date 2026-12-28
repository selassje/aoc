#include "aoc24/day25.hpp"

#include <algorithm>
#include <cstddef>
#include <vector>

namespace aoc24::day25 {

namespace {

// The filled tiles in every column.
using Heights = std::vector<std::size_t>;

Heights
findHeights(const Schematic& schematic)
{
  Heights heights(schematic.front().size());
  for (const auto& row : schematic) {
    for (std::size_t column = 0; column < heights.size(); ++column) {
      if (row.at(column) == '#') {
        ++heights.at(column);
      }
    }
  }
  return heights;
}

}

Result
solve(const Input& input)
{
  std::vector<Heights> locks{};
  std::vector<Heights> keys{};
  for (const auto& schematic : input) {
    const auto isLock = schematic.front().starts_with('#');
    (isLock ? locks : keys).push_back(findHeights(schematic));
  }

  Result result{};
  for (const auto& lock : locks) {
    result.part1 += static_cast<std::size_t>(
      std::ranges::count_if(keys, [&](const Heights& key) {
        const auto rows = input.front().size();
        return std::ranges::equal(
          lock, key, [&](const std::size_t pin, const std::size_t height) {
            return pin + height <= rows;
          });
      }));
  }
  return result;
}

}
