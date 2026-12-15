#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day2;
import std;

using aoc26::day2::Input;

namespace {
auto
readInput(std::string_view path)
{
  auto fileReader = inputs::FileReader{ path };
  auto line = fileReader.readLine();
  if (!line) {
    throw std::runtime_error("expected a non-empty input file");
  }
  return *line;
}
}

TEST_CASE("Aoc26 Day2 Example Obbvb", "[AoC26_Day2]")
{
  const Input input = "obbvb";
  const auto [part1, _] = aoc26::day2::solve(input);
  REQUIRE(part1 == 16);
}

TEST_CASE("Aoc26 Day2 Example Roygbv", "[AoC26_Day2]")
{
  const Input input = "roygbv";
  const auto [part1, _] = aoc26::day2::solve(input);
  REQUIRE(part1 == 11);
}

TEST_CASE("Aoc26 Day2 Example Vbgyor", "[AoC26_Day2]")
{
  const Input input = "vbgyor";
  const auto [part1, _] = aoc26::day2::solve(input);
  REQUIRE(part1 == 30);
}

TEST_CASE("Aoc26 Day2 Example Vvvvvv", "[AoC26_Day2]")
{
  const Input input = "vvvvvv";
  const auto [part1, _] = aoc26::day2::solve(input);
  REQUIRE(part1 == 35);
}

TEST_CASE("Aoc26 Day2 Example Rybryb", "[AoC26_Day2]")
{
  const Input input = "rybryb";
  const auto [_, part2] = aoc26::day2::solve(input);
  REQUIRE(part2 == 32);
}

TEST_CASE("Aoc26 Day2 Example Vrvbvg", "[AoC26_Day2]")
{
  const Input input = "vrvbvg";
  const auto [_, part2] = aoc26::day2::solve(input);
  REQUIRE(part2 == 33);
}

TEST_CASE("Aoc26 Day2 Example Groovyyoyo", "[AoC26_Day2]")
{
  const Input input = "groovyyoyo";
  const auto [_, part2] = aoc26::day2::solve(input);
  REQUIRE(part2 == 55);
}

TEST_CASE("Aoc26 Day2 Example RoygbvRoygbvRoygbv", "[AoC26_Day2]")
{
  const Input input = "roygbvroygbvroygbv";
  const auto [_, part2] = aoc26::day2::solve(input);
  REQUIRE(part2 == 103);
}

TEST_CASE("Aoc26 Day2 Input", "[AoC26_Day2]")
{
  const auto input = readInput(inputs::day2::INPUT);
  const auto [part1, part2] = aoc26::day2::solve(input);
  REQUIRE(part1 == 3475);
  REQUIRE(part2 == 5677);
}
