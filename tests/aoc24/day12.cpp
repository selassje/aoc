#include "day12.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <ranges>
#include <string_view>
#include <vector>

namespace {

using aoc24::day12::Input;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (!line->empty()) {
      input.push_back(*line | std::ranges::to<std::vector<unsigned char>>());
    }
  }
  return input;
}

}

TEST_CASE("Aoc24 Day12 Example1", "[AoC24_Day12]")
{
  const auto [part1, part2] =
    aoc24::day12::solve(readInput(inputs::day12::EXAMPLE1));
  REQUIRE(part1 == 140);
  REQUIRE(part2 == 80);
}

TEST_CASE("Aoc24 Day12 Example2", "[AoC24_Day12]")
{
  const auto [part1, part2] =
    aoc24::day12::solve(readInput(inputs::day12::EXAMPLE2));
  REQUIRE(part1 == 772);
  REQUIRE(part2 == 436);
}

TEST_CASE("Aoc24 Day12 Example3", "[AoC24_Day12]")
{
  const auto [part1, part2] =
    aoc24::day12::solve(readInput(inputs::day12::EXAMPLE3));
  REQUIRE(part1 == 1930);
  REQUIRE(part2 == 1206);
}

TEST_CASE("Aoc24 Day12 Example4", "[AoC24_Day12]")
{
  const auto [_, part2] =
    aoc24::day12::solve(readInput(inputs::day12::EXAMPLE4));
  REQUIRE(part2 == 236);
}

TEST_CASE("Aoc24 Day12 Example5", "[AoC24_Day12]")
{
  const auto [_, part2] =
    aoc24::day12::solve(readInput(inputs::day12::EXAMPLE5));
  REQUIRE(part2 == 368);
}

TEST_CASE("Aoc24 Day12 Example6", "[AoC24_Day12]")
{
  const auto [part1, part2] =
    aoc24::day12::solve(readInput(inputs::day12::EXAMPLE6));
  REQUIRE(part1 == 64);
  REQUIRE(part2 == 48);
}

TEST_CASE("Aoc24 Day12 Input", "[AoC24_Day12]")
{
  const auto [part1, part2] =
    aoc24::day12::solve(readInput(inputs::day12::INPUT));
  REQUIRE(part1 == 1363484);
  REQUIRE(part2 == 838988);
}
