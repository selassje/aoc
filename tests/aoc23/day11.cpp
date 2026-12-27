#include "aoc23/day11.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <string>
#include <string_view>

using aoc23::day11::Input;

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

TEST_CASE("Aoc23 Day11 Example", "[AoC23_Day11]")
{
  const auto input = readInput(inputs::day11::EXAMPLE);
  const auto& [part1, _] = aoc23::day11::solve(input);
  REQUIRE(part1 == 374);
}

TEST_CASE("Aoc23 Day11 Example Expansions", "[AoC23_Day11]")
{
  const auto input = readInput(inputs::day11::EXAMPLE);
  REQUIRE(aoc23::day11::sumDistances(input, 10) == 1030);
  REQUIRE(aoc23::day11::sumDistances(input, 100) == 8410);
}

TEST_CASE("Aoc23 Day11 Input", "[AoC23_Day11]")
{
  const auto input = readInput(inputs::day11::INPUT);
  const auto& [part1, part2] = aoc23::day11::solve(input);
  REQUIRE(part1 == 10885634);
  REQUIRE(part2 == 707505470642);
}
