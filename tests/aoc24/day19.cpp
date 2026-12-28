#include "day19.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <sstream>
#include <string>
#include <string_view>

namespace {

using aoc24::day19::Input;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (line->empty()) {
      continue;
    }
    // The first line has the patterns, separated by commas.
    if (input.patterns.empty()) {
      std::istringstream iss{ *line };
      std::string pattern{};
      while (std::getline(iss >> std::ws, pattern, ',')) {
        input.patterns.push_back(pattern);
      }
    } else {
      input.designs.push_back(*line);
    }
  }
  return input;
}

}

TEST_CASE("Aoc24 Day19 Example", "[AoC24_Day19]")
{
  const auto input = readInput(inputs::day19::EXAMPLE);
  const auto [part1, part2] = aoc24::day19::solve(input);
  REQUIRE(input.patterns.size() == 8);
  REQUIRE(input.designs.size() == 8);
  REQUIRE(part1 == 6);
  REQUIRE(part2 == 16);
}

TEST_CASE("Aoc24 Day19 Input", "[AoC24_Day19]")
{
  const auto [part1, part2] =
    aoc24::day19::solve(readInput(inputs::day19::INPUT));
  REQUIRE(part1 == 308);
  REQUIRE(part2 == 662726441391898);
}
