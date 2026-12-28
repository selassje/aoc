#include "day13.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <string_view>

namespace {

using aoc24::day13::Input;
using aoc24::day13::Machine;
using aoc24::day13::Vector;

// For example "Button A: X+94, Y+34" or "Prize: X=8400, Y=5400".
Vector
parseVector(const std::string& line)
{
  const auto parseCoordinate = [&](const char axis) {
    return std::stoll(line.substr(line.find(axis) + 2));
  };
  return { .x = parseCoordinate('X'), .y = parseCoordinate('Y') };
}

Input
readInput(std::string_view path)
{
  Input input{};
  Machine machine{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (line->starts_with("Button A")) {
      machine.buttonA = parseVector(*line);
    } else if (line->starts_with("Button B")) {
      machine.buttonB = parseVector(*line);
    } else if (line->starts_with("Prize")) {
      machine.prize = parseVector(*line);
      input.push_back(machine);
    }
  }
  return input;
}

}

TEST_CASE("Aoc24 Day13 Example", "[AoC24_Day13]")
{
  const auto input = readInput(inputs::day13::EXAMPLE);
  const auto [part1, part2] = aoc24::day13::solve(input);
  REQUIRE(input.size() == 4);
  REQUIRE(part1 == 480);
  REQUIRE(part2 == 875318608908);
}

TEST_CASE("Aoc24 Day13 Input", "[AoC24_Day13]")
{
  const auto [part1, part2] =
    aoc24::day13::solve(readInput(inputs::day13::INPUT));
  REQUIRE(part1 == 37128);
  REQUIRE(part2 == 74914228471331);
}
