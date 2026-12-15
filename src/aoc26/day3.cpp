module aoc26.day3;

import std;
import aoc.matrix;

using aoc26::day3::Input;
using aoc26::day3::Result;
using Grid = aoc::matrix::Matrix<bool>;

namespace {

auto
findCommonTreeColumns(const Grid& grid, std::size_t row1, std::size_t row2)
{
  std::vector<std::size_t> columns{};
  for (std::size_t x = 0; x < grid.width(); ++x) {
    if (grid[x, row1] && grid[x, row2]) {
      columns.push_back(x);
    }
  }
  return columns;
}

std::uint64_t
countSquaresForRowPair(const Grid& grid, std::size_t row1, std::size_t row2)
{
  const auto side = row2 - row1;
  const auto columns = findCommonTreeColumns(grid, row1, row2);
  const std::set<std::size_t> columnSet(columns.begin(), columns.end());

  std::uint64_t count = 0;
  for (const auto x : columns) {
    if (columnSet.contains(x + side)) {
      ++count;
    }
  }
  return count;
}

std::uint64_t
solvePart1(const Grid& grid)
{
  const auto height = grid.height();

  std::uint64_t total = 0;
  for (std::size_t row1 = 0; row1 < height; ++row1) {
    for (std::size_t row2 = row1 + 1; row2 < height; ++row2) {
      total += countSquaresForRowPair(grid, row1, row2);
    }
  }
  return total;
}

using TreePoint = std::pair<std::int64_t, std::int64_t>;
using TreePoints = std::set<TreePoint>;

auto
findTreePoints(const Grid& grid)
{
  TreePoints points{};
  for (const auto& positionValue : grid.find(true)) {
    points.insert({ static_cast<std::int64_t>(positionValue.x),
                    static_cast<std::int64_t>(positionValue.y) });
  }
  return points;
}

std::uint64_t
solvePart2(const Grid& grid)
{
  const auto points = findTreePoints(grid);
  const std::vector<TreePoint> pointList(points.begin(), points.end());

  std::uint64_t total = 0;
  for (const auto& a : pointList) {
    for (const auto& b : pointList) {
      if (a == b) {
        continue;
      }
      const auto dx = b.first - a.first;
      const auto dy = b.second - a.second;
      const auto rx = -dy;
      const auto ry = dx;
      const TreePoint c{ b.first + rx, b.second + ry };
      const TreePoint d{ a.first + rx, a.second + ry };
      if (points.contains(c) && points.contains(d)) {
        ++total;
      }
    }
  }
  return total / 4;
}

}

namespace aoc26::day3 {

Result
solve(const Input& input)
{
  const Grid grid(input, [](char c) { return c == '#'; });
  return { solvePart1(grid), solvePart2(grid) };
}

}
