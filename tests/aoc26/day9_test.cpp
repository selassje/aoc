#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day9;
import std;

using aoc26::day9::Input;
using aoc26::day9::Tile;

namespace {

Tile
parseTile(char c)
{
  switch (c) {
    case '#':
      return Tile::Obstruction;
    case '.':
      return Tile::Damaged;
    case '|':
      return Tile::Vertical;
    case '-':
      return Tile::Horizontal;
    case 'F':
      return Tile::DownRight;
    case '7':
      return Tile::DownLeft;
    case 'L':
      return Tile::UpRight;
    case 'J':
      return Tile::UpLeft;
    default:
      throw std::runtime_error(std::string("Unexpected tile: ") + c);
  }
}

Input
readInput(std::string_view path)
{
  Input input{};
  auto fileReader = inputs::FileReader{ path };
  while (auto line = fileReader.readLine()) {
    if (!line->empty()) {
      input.push_back(*line | std::views::transform(parseTile) |
                      std::ranges::to<std::vector>());
    }
  }
  return input;
}

}

TEST_CASE("Aoc26 Day9 Parsing", "[AoC26_Day9]")
{
  const auto input = readInput(inputs::day9::EXAMPLE_3);
  REQUIRE(input.at(0).at(0) == Tile::Damaged);
  REQUIRE(input.at(1).at(1) == Tile::Vertical);
  REQUIRE(input.at(1).at(3) == Tile::DownRight);
  REQUIRE(input.at(2).at(7) == Tile::Horizontal);
  REQUIRE(input.at(3).at(3) == Tile::UpRight);
  REQUIRE(input.at(3).at(9) == Tile::UpLeft);
  REQUIRE(input.at(4).at(4) == Tile::Obstruction);
  REQUIRE(input.at(6).at(2) == Tile::DownLeft);
}

TEST_CASE("Aoc26 Day9 Example", "[AoC26_Day9]")
{
  const auto [part1, part2] =
    aoc26::day9::solve(readInput(inputs::day9::EXAMPLE));
  REQUIRE(part1 == 290521);
  REQUIRE(part2 == 662985);
}

TEST_CASE("Aoc26 Day9 Example 2", "[AoC26_Day9]")
{
  const auto [part1, _] =
    aoc26::day9::solve(readInput(inputs::day9::EXAMPLE_2));
  REQUIRE(part1 == 50104);
}

TEST_CASE("Aoc26 Day9 Example 3", "[AoC26_Day9]")
{
  const auto [part1, part2] =
    aoc26::day9::solve(readInput(inputs::day9::EXAMPLE_3));
  REQUIRE(part1 == 1853455);
  REQUIRE(part2 == 2663193);
}

TEST_CASE("Aoc26 Day9 Input Parsing", "[AoC26_Day9]")
{
  const auto input = readInput(inputs::day9::INPUT);
  REQUIRE(input.size() == 140);
  REQUIRE(std::ranges::all_of(input, [&input](const auto& row) {
    return row.size() == input.front().size();
  }));
}

TEST_CASE("Aoc26 Day9 Input", "[AoC26_Day9]")
{
  const auto [part1, part2] =
    aoc26::day9::solve(readInput(inputs::day9::INPUT));
  REQUIRE(part1 == 7949369805);
  REQUIRE(part2 == 8699156735);
}
