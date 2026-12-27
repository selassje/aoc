#include "aoc23/day14.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <string>
#include <string_view>

using aoc23::day14::Input;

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

TEST_CASE("Aoc23 Day14 Example", "[AoC23_Day14]")
{
  const auto input = readInput(inputs::day14::EXAMPLE);
  const auto& [part1, part2] = aoc23::day14::solve(input);
  REQUIRE(part1 == 136);
  REQUIRE(part2 == 64);
}

TEST_CASE("Aoc23 Day14 Input", "[AoC23_Day14]")
{
  const auto input = readInput(inputs::day14::INPUT);
  const auto& [part1, part2] = aoc23::day14::solve(input);
  REQUIRE(part1 == 105784);
  REQUIRE(part2 == 91286);
}
