#include "day16.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string_view>

namespace {

using aoc24::day16::Input;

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

TEST_CASE("Aoc24 Day16 Example1", "[AoC24_Day16]")
{
  const auto [part1, part2] =
    aoc24::day16::solve(readInput(inputs::day16::EXAMPLE1));
  REQUIRE(part1 == 7036);
  REQUIRE(part2 == 45);
}

TEST_CASE("Aoc24 Day16 Example2", "[AoC24_Day16]")
{
  const auto [part1, part2] =
    aoc24::day16::solve(readInput(inputs::day16::EXAMPLE2));
  REQUIRE(part1 == 11048);
  REQUIRE(part2 == 64);
}

TEST_CASE("Aoc24 Day16 Input", "[AoC24_Day16]")
{
  const auto [part1, part2] =
    aoc24::day16::solve(readInput(inputs::day16::INPUT));
  REQUIRE(part1 == 66404);
  REQUIRE(part2 == 433);
}
