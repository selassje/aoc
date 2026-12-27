#include "aoc23/day23.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <string>
#include <string_view>

using aoc23::day23::Input;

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

TEST_CASE("Aoc23 Day23 Example", "[AoC23_Day23]")
{
  const auto input = readInput(inputs::day23::EXAMPLE);
  const auto& [part1, part2] = aoc23::day23::solve(input);
  REQUIRE(part1 == 94);
  REQUIRE(part2 == 154);
}

TEST_CASE("Aoc23 Day23 Input", "[AoC23_Day23]")
{
  const auto input = readInput(inputs::day23::INPUT);
  const auto& [part1, part2] = aoc23::day23::solve(input);
  REQUIRE(part1 == 2086);
  REQUIRE(part2 == 6526);
}
