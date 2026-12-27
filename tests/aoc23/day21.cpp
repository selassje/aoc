#include "aoc23/day21.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <string>
#include <string_view>

using aoc23::day21::Input;

namespace {

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  std::string line{};
  Input input{};
  while (std::getline(ifs, line)) {
    if (!line.empty()) {
      input.push_back(line);
    }
  }
  return input;
}

}

TEST_CASE("Aoc23 Day21 Example", "[AoC23_Day21]")
{
  const auto input = readInput(inputs::day21::EXAMPLE);
  REQUIRE(aoc23::day21::countReachable(input, 1) == 2);
  REQUIRE(aoc23::day21::countReachable(input, 2) == 4);
  REQUIRE(aoc23::day21::countReachable(input, 3) == 6);
  REQUIRE(aoc23::day21::countReachable(input, 6) == 16);
}

TEST_CASE("Aoc23 Day21 Example Infinite", "[AoC23_Day21]")
{
  const auto input = readInput(inputs::day21::EXAMPLE);
  REQUIRE(aoc23::day21::countReachableInfinite(input, 6) == 16);
  REQUIRE(aoc23::day21::countReachableInfinite(input, 10) == 50);
  REQUIRE(aoc23::day21::countReachableInfinite(input, 50) == 1594);
  REQUIRE(aoc23::day21::countReachableInfinite(input, 100) == 6536);
  REQUIRE(aoc23::day21::countReachableInfinite(input, 500) == 167004);
  REQUIRE(aoc23::day21::countReachableInfinite(input, 1000) == 668697);
  REQUIRE(aoc23::day21::countReachableInfinite(input, 5000) == 16733044);
}

TEST_CASE("Aoc23 Day21 Input", "[AoC23_Day21]")
{
  const auto input = readInput(inputs::day21::INPUT);
  const auto& [part1, part2] = aoc23::day21::solve(input);
  REQUIRE(part1 == 3858);
  REQUIRE(part2 == 636350496972143);
}
