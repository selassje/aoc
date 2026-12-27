#include "aoc23/day18.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <ios>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

using aoc23::day18::Direction;
using aoc23::day18::Input;
using aoc23::day18::Step;

namespace {

Direction
charToDirection(const char c)
{
  using enum Direction;
  switch (c) {
    case 'R':
      return Right;
    case 'D':
      return Down;
    case 'L':
      return Left;
    case 'U':
      return Up;
    default:
      throw std::invalid_argument("Unknown direction");
  }
}

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  std::string line{};
  Input input{};
  while (std::getline(ifs, line)) {
    if (line.empty()) {
      continue;
    }
    std::istringstream iss{ line };
    char direction{};
    Step step{};
    iss >> direction >> step.distance;
    iss.ignore(std::numeric_limits<std::streamsize>::max(), '#');
    std::getline(iss, step.color, ')');
    step.direction = charToDirection(direction);
    input.push_back(step);
  }
  return input;
}

}

TEST_CASE("Aoc23 Day18 Example", "[AoC23_Day18]")
{
  const auto input = readInput(inputs::day18::EXAMPLE);
  const auto& [part1, part2] = aoc23::day18::solve(input);
  REQUIRE(input.front().color == "70c710");
  REQUIRE(part1 == 62);
  REQUIRE(part2 == 952408144115);
}

TEST_CASE("Aoc23 Day18 Input", "[AoC23_Day18]")
{
  const auto input = readInput(inputs::day18::INPUT);
  const auto& [part1, part2] = aoc23::day18::solve(input);
  REQUIRE(part1 == 52231);
  REQUIRE(part2 == 57196493937398);
}
