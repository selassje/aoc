#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day6;
import std;

using aoc26::day6::Input;
using aoc26::day6::Light;

namespace {

std::uint64_t
parseNumber(std::string_view text)
{
  std::uint64_t value{};
  const auto* const end = std::to_address(text.end());
  const auto result = std::from_chars(text.data(), end, value);
  if (std::make_error_code(result.ec) || result.ptr != end) {
    throw std::runtime_error("Invalid light id: " + std::string(text));
  }
  return value;
}

Light
parseLight(std::string_view line)
{
  const auto dash = line.find('-');
  if (dash == std::string_view::npos) {
    throw std::runtime_error("Expected '-' in line: " + std::string(line));
  }
  Light light{ .id = parseNumber(line.substr(0, dash)), .neighbors = {} };
  for (const auto neighbor : line.substr(dash + 1) | std::views::split(',')) {
    light.neighbors.push_back(parseNumber(std::string_view(neighbor)));
  }
  return light;
}

auto
readInput(std::string_view path)
{
  Input input{};
  auto fileReader = inputs::FileReader{ path };
  while (auto line = fileReader.readLine()) {
    if (!line->empty()) {
      input.push_back(parseLight(*line));
    }
  }
  if (input.empty()) {
    throw std::runtime_error("expected at least one light in the input file");
  }
  return input;
}

}

TEST_CASE("Aoc26 Day6 Parsing", "[AoC26_Day6]")
{
  const auto input = readInput(inputs::day6::EXAMPLE);
  REQUIRE(input.size() == 7);
  REQUIRE(input.at(0).id == 7);
  REQUIRE(input.at(0).neighbors == std::vector<std::uint64_t>{ 8 });
  REQUIRE(input.at(3).id == 5);
  REQUIRE(input.at(3).neighbors == std::vector<std::uint64_t>{ 7, 6, 2 });
  REQUIRE(input.at(6).id == 8);
  REQUIRE(input.at(6).neighbors == std::vector<std::uint64_t>{ 3 });
}

TEST_CASE("Aoc26 Day6 Example", "[AoC26_Day6]")
{
  const auto input = readInput(inputs::day6::EXAMPLE);
  const auto [part1, _] = aoc26::day6::solve(input);
  REQUIRE(part1 == 6);
}
