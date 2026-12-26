#include "aoc24/day12.hpp"

#include <array>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace aoc24::day12 {

namespace {

using Plot = std::pair<std::ptrdiff_t, std::ptrdiff_t>;

constexpr std::array<Plot, 4> NEIGHBOURS{
  Plot{ -1, 0 },
  Plot{ 1, 0 },
  Plot{ 0, -1 },
  Plot{ 0, 1 },
};

constexpr std::array<Plot, 4> DIAGONALS{
  Plot{ -1, -1 },
  Plot{ -1, 1 },
  Plot{ 1, -1 },
  Plot{ 1, 1 },
};

std::optional<unsigned char>
plantAt(const Input& input, std::ptrdiff_t row, std::ptrdiff_t col)
{
  if (row < 0 || col < 0) {
    return std::nullopt;
  }
  const auto r = static_cast<std::size_t>(row);
  const auto c = static_cast<std::size_t>(col);
  if (r >= input.size() || c >= input.at(r).size()) {
    return std::nullopt;
  }
  return input.at(r).at(c);
}

struct Region
{
  std::size_t area;
  std::size_t perimeter;
  // A region has as many sides as corners.
  std::size_t sides;
};

// Flood fills the region containing start, marking its plots as visited.
Region
measureRegion(const Input& input,
              std::vector<std::vector<bool>>& visited,
              Plot start)
{
  const auto plant = plantAt(input, start.first, start.second);
  const auto sameRegion = [&](std::ptrdiff_t row, std::ptrdiff_t col) {
    return plantAt(input, row, col) == plant;
  };
  const auto markVisited = [&visited](Plot plot) {
    auto&& cell = visited.at(static_cast<std::size_t>(plot.first))
                    .at(static_cast<std::size_t>(plot.second));
    const bool wasVisited = cell;
    cell = true;
    return wasVisited;
  };

  Region region{ .area = 0, .perimeter = 0, .sides = 0 };
  std::vector<Plot> stack{ start };
  markVisited(start);
  while (!stack.empty()) {
    const auto [row, col] = stack.back();
    stack.pop_back();
    ++region.area;
    for (const auto& [dRow, dCol] : NEIGHBOURS) {
      if (!sameRegion(row + dRow, col + dCol)) {
        ++region.perimeter;
      } else if (!markVisited({ row + dRow, col + dCol })) {
        stack.emplace_back(row + dRow, col + dCol);
      }
    }
    for (const auto& [dRow, dCol] : DIAGONALS) {
      const bool vertical = sameRegion(row + dRow, col);
      const bool horizontal = sameRegion(row, col + dCol);
      const bool diagonal = sameRegion(row + dRow, col + dCol);
      const bool convex = !vertical && !horizontal;
      const bool concave = vertical && horizontal && !diagonal;
      if (convex || concave) {
        ++region.sides;
      }
    }
  }
  return region;
}

}

Result
solve(const Input& input)
{
  std::vector<std::vector<bool>> visited{};
  for (const auto& row : input) {
    visited.emplace_back(row.size(), false);
  }
  Result result{ .part1 = 0, .part2 = 0 };
  for (std::size_t row = 0; row < input.size(); ++row) {
    for (std::size_t col = 0; col < input.at(row).size(); ++col) {
      if (visited.at(row).at(col)) {
        continue;
      }
      const auto region = measureRegion(
        input,
        visited,
        { static_cast<std::ptrdiff_t>(row), static_cast<std::ptrdiff_t>(col) });
      result.part1 += region.area * region.perimeter;
      result.part2 += region.area * region.sides;
    }
  }
  return result;
}

}
