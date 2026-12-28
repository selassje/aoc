#include "day20.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <array>
#include <cstddef>
#include <string_view>

namespace {

using aoc24::day20::Input;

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

TEST_CASE("Aoc24 Day20 Example", "[AoC24_Day20]")
{
  struct Expected
  {
    aoc24::day20::Rules rules;
    std::size_t count;
  };
  constexpr auto cases = std::to_array<Expected>({
    { .rules = { .maxDuration = 2, .minSaved = 1 }, .count = 44 },
    { .rules = { .maxDuration = 2, .minSaved = 12 }, .count = 8 },
    { .rules = { .maxDuration = 2, .minSaved = 20 }, .count = 5 },
    { .rules = { .maxDuration = 2, .minSaved = 40 }, .count = 2 },
    { .rules = { .maxDuration = 2, .minSaved = 64 }, .count = 1 },
    { .rules = { .maxDuration = 2, .minSaved = 65 }, .count = 0 },
    { .rules = { .maxDuration = 20, .minSaved = 50 }, .count = 285 },
    { .rules = { .maxDuration = 20, .minSaved = 72 }, .count = 29 },
    { .rules = { .maxDuration = 20, .minSaved = 76 }, .count = 3 },
    { .rules = { .maxDuration = 20, .minSaved = 77 }, .count = 0 },
  });
  const auto input = readInput(inputs::day20::EXAMPLE);
  for (const auto& [rules, count] : cases) {
    REQUIRE(aoc24::day20::countCheats(input, rules) == count);
  }
}

TEST_CASE("Aoc24 Day20 Input", "[AoC24_Day20]")
{
  const auto [part1, part2] =
    aoc24::day20::solve(readInput(inputs::day20::INPUT));
  REQUIRE(part1 == 1399);
  REQUIRE(part2 == 994807);
}
