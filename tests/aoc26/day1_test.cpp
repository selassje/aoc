#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day1;
import std;

using aoc26::day1::Input;

namespace {
auto
readInput(std::string_view path)
{
  Input input{};
  auto fileReader = inputs::FileReader{ path };
  while (auto line = fileReader.readLine()) {
    const auto [id] = inputs::parseLine<std::uint64_t>(*line);
    input.push_back(id);
  }
  return input;
}
}

TEST_CASE("Aoc26 Day1 Example", "[AoC26_Day1]")
{
  const auto input = readInput(inputs::day1::EXAMPLE);
  const auto [part1, part2] = aoc26::day1::solve(input);
  REQUIRE(part1 == 186276);
  REQUIRE(part2 == 193050);
}

TEST_CASE("Aoc26 Day1 Input", "[AoC26_Day1]")
{
  const auto input = readInput(inputs::day1::INPUT);
  const auto [part1, part2] = aoc26::day1::solve(input);
  REQUIRE(part1 == 41573070);
  REQUIRE(part2 == 171338496);
}
