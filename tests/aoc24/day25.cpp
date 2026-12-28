#include "day25.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string_view>

namespace {

using aoc24::day25::Input;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  auto isNew = true;
  while (const auto line = fileReader.readLine()) {
    if (line->empty()) {
      isNew = true;
      continue;
    }
    if (isNew) {
      input.emplace_back();
      isNew = false;
    }
    input.back().push_back(*line);
  }
  return input;
}

}

TEST_CASE("Aoc24 Day25 Example", "[AoC24_Day25]")
{
  const auto input = readInput(inputs::day25::EXAMPLE);
  REQUIRE(input.size() == 5);
  REQUIRE(aoc24::day25::solve(input).part1 == 3);
}

TEST_CASE("Aoc24 Day25 Input", "[AoC24_Day25]")
{
  const auto input = readInput(inputs::day25::INPUT);
  REQUIRE(aoc24::day25::solve(input).part1 == 2824);
}
