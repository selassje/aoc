#include "day24.hpp"

#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

using aoc22::day24::Input;
using aoc22::day24::Tile;

namespace {

Tile
parseTile(char c)
{
  switch (c) {
    case '#':
      return Tile::Wall;
    case '.':
      return Tile::Ground;
    case '^':
      return Tile::Up;
    case 'v':
      return Tile::Down;
    case '<':
      return Tile::Left;
    case '>':
      return Tile::Right;
    default:
      throw std::runtime_error(std::string("Unexpected tile: ") + c);
  }
}

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  Input input{};
  std::string line{};
  while (std::getline(ifs, line)) {
    if (line.empty()) {
      continue;
    }
    std::vector<Tile> row{};
    for (const char c : line) {
      row.push_back(parseTile(c));
    }
    input.push_back(std::move(row));
  }
  return input;
}

}

TEST_CASE("Day24 Parsing", "[Day24]")
{
  const auto input = readInput(inputs::day24::EXAMPLE);
  REQUIRE(input.size() == 6);
  REQUIRE(input.front().size() == 8);
  REQUIRE(input.front().at(0) == Tile::Wall);
  REQUIRE(input.front().at(1) == Tile::Ground);
  REQUIRE(input.at(1).at(1) == Tile::Right);
  REQUIRE(input.at(1).at(4) == Tile::Left);
  REQUIRE(input.at(1).at(5) == Tile::Up);
  REQUIRE(input.at(3).at(2) == Tile::Down);
  REQUIRE(input.back().at(6) == Tile::Ground);
}

TEST_CASE("Day24 Example", "[Day24]")
{
  const auto input = readInput(inputs::day24::EXAMPLE);
  const auto& [part1, part2] = aoc22::day24::solve(input);
  REQUIRE(part1 == 18);
  REQUIRE(part2 == 54);
}

TEST_CASE("Day24 Input Parsing", "[Day24]")
{
  const auto input = readInput(inputs::day24::INPUT);
  REQUIRE(input.size() == 27);
  REQUIRE(std::ranges::all_of(
    input, [](const auto& row) { return row.size() == 122; }));
  const auto blizzards = std::ranges::fold_left(
    input, std::size_t{ 0 }, [](std::size_t count, const auto& row) {
      return count +
             static_cast<std::size_t>(std::ranges::count_if(row, [](Tile tile) {
               return tile != Tile::Wall && tile != Tile::Ground;
             }));
    });
  REQUIRE(blizzards == 2692);
}

TEST_CASE("Day24 Input", "[Day24]")
{
  const auto input = readInput(inputs::day24::INPUT);
  const auto& [part1, part2] = aoc22::day24::solve(input);
  REQUIRE(part1 == 288);
  REQUIRE(part2 == 861);
}
