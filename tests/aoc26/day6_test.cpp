#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day6;
import std;

using aoc26::day6::Coordinates;
using aoc26::day6::FixedLight;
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
readLights(std::string_view path)
{
  std::vector<Light> input{};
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

Input
readInput(std::string_view path,
          const std::array<FixedLight, 3>& fixedLights,
          std::uint64_t queriedId)
{
  return {
    .lights = readLights(path),
    .fixedLights = fixedLights,
    .queriedId = queriedId,
  };
}

constexpr std::array<FixedLight, 3> EXAMPLE_FIXED_LIGHTS{
  {
    { .id = 1, .coordinates = { .x = 11, .y = 20 } },
    { .id = 2, .coordinates = { .x = 10, .y = 22 } },
    { .id = 3, .coordinates = { .x = 12, .y = 20 } },
  },
};

constexpr std::array<FixedLight, 3> INPUT_FIXED_LIGHTS{
  {
    { .id = 1, .coordinates = { .x = 47, .y = 30 } },
    { .id = 2, .coordinates = { .x = 29, .y = 59 } },
    { .id = 3, .coordinates = { .x = 56, .y = 35 } },
  },
};

}

TEST_CASE("Aoc26 Day6 Parsing", "[AoC26_Day6]")
{
  const auto lights = readLights(inputs::day6::EXAMPLE);
  REQUIRE(lights.size() == 7);
  REQUIRE(lights.at(0).id == 7);
  REQUIRE(lights.at(0).neighbors == std::vector<std::uint64_t>{ 8 });
  REQUIRE(lights.at(3).id == 5);
  REQUIRE(lights.at(3).neighbors == std::vector<std::uint64_t>{ 7, 6, 2 });
  REQUIRE(lights.at(6).id == 8);
  REQUIRE(lights.at(6).neighbors == std::vector<std::uint64_t>{ 3 });
}

TEST_CASE("Aoc26 Day6 Example", "[AoC26_Day6]")
{
  const auto input = readInput(inputs::day6::EXAMPLE, EXAMPLE_FIXED_LIGHTS, 7);
  const auto [part1, part2] = aoc26::day6::solve(input);
  REQUIRE(part1 == 6);
  REQUIRE(part2 == Coordinates{ .x = 12, .y = 22 });
}

TEST_CASE("Aoc26 Day6 Input", "[AoC26_Day6]")
{
  const auto input = readInput(inputs::day6::INPUT, INPUT_FIXED_LIGHTS, 2026);
  const auto [part1, part2] = aoc26::day6::solve(input);
  REQUIRE(part1 == 596);
  REQUIRE(part2 == Coordinates{ .x = 46, .y = 58 });
}
