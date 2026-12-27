#include "aoc23/day15.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <string_view>

using aoc23::day15::Input;

namespace {

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  std::string line{};
  Input input{};
  while (std::getline(ifs, line)) {
    std::istringstream iss{ line };
    std::string step{};
    while (std::getline(iss, step, ',')) {
      input.push_back(step);
    }
  }
  return input;
}

}

TEST_CASE("Aoc23 Day15 Hash", "[AoC23_Day15]")
{
  REQUIRE(aoc23::day15::hash("HASH") == 52);
}

TEST_CASE("Aoc23 Day15 Example", "[AoC23_Day15]")
{
  const auto input = readInput(inputs::day15::EXAMPLE);
  const auto& [part1, part2] = aoc23::day15::solve(input);
  REQUIRE(input.size() == 11);
  REQUIRE(part1 == 1320);
  REQUIRE(part2 == 145);
}

TEST_CASE("Aoc23 Day15 Input", "[AoC23_Day15]")
{
  const auto input = readInput(inputs::day15::INPUT);
  const auto& [part1, part2] = aoc23::day15::solve(input);
  REQUIRE(part1 == 505379);
  REQUIRE(part2 == 263211);
}
