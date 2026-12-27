#include "aoc23/day16.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <string>
#include <string_view>

using aoc23::day16::Input;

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

TEST_CASE("Aoc23 Day16 Example", "[AoC23_Day16]")
{
  const auto input = readInput(inputs::day16::EXAMPLE);
  const auto& [part1, part2] = aoc23::day16::solve(input);
  REQUIRE(part1 == 46);
  REQUIRE(part2 == 51);
}

TEST_CASE("Aoc23 Day16 Input", "[AoC23_Day16]")
{
  const auto input = readInput(inputs::day16::INPUT);
  const auto& [part1, part2] = aoc23::day16::solve(input);
  REQUIRE(part1 == 7884);
  REQUIRE(part2 == 8185);
}
