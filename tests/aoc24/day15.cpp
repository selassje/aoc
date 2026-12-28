#include "day15.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string_view>

namespace {

using aoc24::day15::Input;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (line->starts_with('#')) {
      input.warehouse.push_back(*line);
    } else {
      input.moves += *line;
    }
  }
  return input;
}

}

TEST_CASE("Aoc24 Day15 Example1", "[AoC24_Day15]")
{
  const auto input = readInput(inputs::day15::EXAMPLE1);
  const auto [part1, part2] = aoc24::day15::solve(input);
  REQUIRE(input.moves.size() == 700);
  REQUIRE(part1 == 10092);
  REQUIRE(part2 == 9021);
}

TEST_CASE("Aoc24 Day15 Example2", "[AoC24_Day15]")
{
  const auto [part1, _] =
    aoc24::day15::solve(readInput(inputs::day15::EXAMPLE2));
  REQUIRE(part1 == 2028);
}

TEST_CASE("Aoc24 Day15 Example3", "[AoC24_Day15]")
{
  const auto [_, part2] =
    aoc24::day15::solve(readInput(inputs::day15::EXAMPLE3));
  REQUIRE(part2 == 618);
}

TEST_CASE("Aoc24 Day15 Input", "[AoC24_Day15]")
{
  const auto [part1, part2] =
    aoc24::day15::solve(readInput(inputs::day15::INPUT));
  REQUIRE(part1 == 1441031);
  REQUIRE(part2 == 1425169);
}
