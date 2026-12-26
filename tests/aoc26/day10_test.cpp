#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day10;
import std;

using aoc26::day10::Input;
using aoc26::day10::Region;
using aoc26::day10::Tile;

namespace {

Tile
parseTile(char c)
{
  switch (c) {
    case '#':
      return Tile::Crystal;
    case '.':
      return Tile::Path;
    case '@':
      return Tile::Robot;
    case 'S':
      return Tile::Shelter;
    default:
      throw std::runtime_error(std::string("Unexpected tile: ") + c);
  }
}

Input
readInput(std::string_view path)
{
  Input input{};
  Region region{};
  auto fileReader = inputs::FileReader{ path };
  while (auto line = fileReader.readLine()) {
    if (line->empty()) {
      if (!region.empty()) {
        input.push_back(std::move(region));
        region.clear();
      }
    } else {
      region.push_back(*line | std::views::transform(parseTile) |
                       std::ranges::to<std::vector>());
    }
  }
  if (!region.empty()) {
    input.push_back(std::move(region));
  }
  return input;
}

std::size_t
countTiles(const Region& region, Tile tile)
{
  return std::ranges::fold_left(
    region, std::size_t{ 0 }, [tile](std::size_t count, const auto& row) {
      return count + static_cast<std::size_t>(std::ranges::count(row, tile));
    });
}

}

TEST_CASE("Aoc26 Day10 Parsing", "[AoC26_Day10]")
{
  const auto input = readInput(inputs::day10::EXAMPLE);
  REQUIRE(input.size() == 3);
  REQUIRE(input.at(0).size() == 7);
  REQUIRE(input.at(0).at(0).size() == 19);
  REQUIRE(input.at(0).at(0).at(0) == Tile::Crystal);
  REQUIRE(input.at(0).at(1).at(1) == Tile::Robot);
  REQUIRE(input.at(0).at(1).at(3) == Tile::Path);
  REQUIRE(input.at(0).at(5).at(5) == Tile::Shelter);
  REQUIRE(countTiles(input.at(0), Tile::Robot) == 3);
  REQUIRE(countTiles(input.at(1), Tile::Robot) == 4);
  REQUIRE(countTiles(input.at(2), Tile::Robot) == 3);
}

TEST_CASE("Aoc26 Day10 Example", "[AoC26_Day10]")
{
  const auto [part1, part2] =
    aoc26::day10::solve(readInput(inputs::day10::EXAMPLE));
  REQUIRE(part1 == 48384);
  REQUIRE(part2 == 11424);
}

TEST_CASE("Aoc26 Day10 Input Parsing", "[AoC26_Day10]")
{
  const auto input = readInput(inputs::day10::INPUT);
  REQUIRE(input.size() == 5);
  REQUIRE(std::ranges::all_of(input, [](const Region& region) {
    return countTiles(region, Tile::Robot) == countTiles(region, Tile::Shelter);
  }));
}

TEST_CASE("Aoc26 Day10 Input", "[AoC26_Day10]")
{
  const auto [part1, part2] =
    aoc26::day10::solve(readInput(inputs::day10::INPUT));
  REQUIRE(part1 == 45237104640);
  REQUIRE(part2 == 949939200);
}
