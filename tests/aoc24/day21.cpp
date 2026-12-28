#include "day21.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string_view>

namespace {

using aoc24::day21::Input;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (!line->empty()) {
      input.push_back(*line);
    }
  }
  return input;
}

}

TEST_CASE("Aoc24 Day21 Presses", "[AoC24_Day21]")
{
  using aoc24::day21::countPresses;
  REQUIRE(countPresses("029A", 0) == 12);
  REQUIRE(countPresses("029A", 1) == 28);
  REQUIRE(countPresses("029A", 2) == 68);
  REQUIRE(countPresses("980A", 2) == 60);
  REQUIRE(countPresses("179A", 2) == 68);
  REQUIRE(countPresses("456A", 2) == 64);
  REQUIRE(countPresses("379A", 2) == 64);
}

TEST_CASE("Aoc24 Day21 Example", "[AoC24_Day21]")
{
  const auto input = readInput(inputs::day21::EXAMPLE);
  const auto [part1, part2] = aoc24::day21::solve(input);
  REQUIRE(input.size() == 5);
  REQUIRE(part1 == 126384);
  REQUIRE(part2 == 154115708116294);
}

TEST_CASE("Aoc24 Day21 Input", "[AoC24_Day21]")
{
  const auto [part1, part2] =
    aoc24::day21::solve(readInput(inputs::day21::INPUT));
  REQUIRE(part1 == 217662);
  REQUIRE(part2 == 263617786809000);
}
