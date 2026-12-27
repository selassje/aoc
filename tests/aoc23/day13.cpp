#include "aoc23/day13.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <string>
#include <string_view>

using aoc23::day13::Input;
using aoc23::day13::Pattern;

namespace {

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  std::string line{};
  Input input{};
  Pattern pattern{};
  while (std::getline(ifs, line)) {
    if (!line.empty()) {
      pattern.push_back(line);
    } else if (!pattern.empty()) {
      input.push_back(pattern);
      pattern.clear();
    }
  }
  if (!pattern.empty()) {
    input.push_back(pattern);
  }
  return input;
}

}

TEST_CASE("Aoc23 Day13 Example", "[AoC23_Day13]")
{
  const auto input = readInput(inputs::day13::EXAMPLE);
  const auto& [part1, part2] = aoc23::day13::solve(input);
  REQUIRE(input.size() == 2);
  REQUIRE(part1 == 405);
  REQUIRE(part2 == 400);
}

TEST_CASE("Aoc23 Day13 Input", "[AoC23_Day13]")
{
  const auto input = readInput(inputs::day13::INPUT);
  const auto& [part1, part2] = aoc23::day13::solve(input);
  REQUIRE(part1 == 33047);
  REQUIRE(part2 == 28806);
}
