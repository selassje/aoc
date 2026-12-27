#include "aoc23/day17.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <fstream>
#include <string>
#include <string_view>
#include <vector>

using aoc23::day17::Input;

namespace {

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  std::string line{};
  Input input{};
  while (std::getline(ifs, line)) {
    if (line.empty()) {
      continue;
    }
    std::vector<std::size_t> row{};
    for (const char c : line) {
      row.push_back(static_cast<std::size_t>(c - '0'));
    }
    input.push_back(row);
  }
  return input;
}

}

TEST_CASE("Aoc23 Day17 Example", "[AoC23_Day17]")
{
  const auto input = readInput(inputs::day17::EXAMPLE);
  const auto& [part1, part2] = aoc23::day17::solve(input);
  REQUIRE(part1 == 102);
  REQUIRE(part2 == 94);
}

TEST_CASE("Aoc23 Day17 Example2", "[AoC23_Day17]")
{
  const auto input = readInput(inputs::day17::EXAMPLE2);
  const auto& [_, part2] = aoc23::day17::solve(input);
  REQUIRE(part2 == 71);
}

TEST_CASE("Aoc23 Day17 Input", "[AoC23_Day17]")
{
  const auto input = readInput(inputs::day17::INPUT);
  const auto& [part1, part2] = aoc23::day17::solve(input);
  REQUIRE(part1 == 668);
  REQUIRE(part2 == 788);
}
