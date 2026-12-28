#include "day14.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <sstream>
#include <string_view>

namespace {

using aoc24::day14::Input;
using aoc24::day14::Robot;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (line->empty()) {
      continue;
    }
    // For example "p=0,4 v=3,-3".
    std::istringstream iss{ *line };
    Robot robot{};
    char skipped{};
    iss >> skipped >> skipped >> robot.position.x >> skipped >>
      robot.position.y;
    iss >> skipped >> skipped >> robot.velocity.x >> skipped >>
      robot.velocity.y;
    input.push_back(robot);
  }
  return input;
}

}

TEST_CASE("Aoc24 Day14 Example", "[AoC24_Day14]")
{
  const auto input = readInput(inputs::day14::EXAMPLE);
  REQUIRE(input.size() == 12);
  REQUIRE(aoc24::day14::findSafetyFactor(input, { .x = 11, .y = 7 }) == 12);
}

TEST_CASE("Aoc24 Day14 Input", "[AoC24_Day14]")
{
  const auto [part1, part2] =
    aoc24::day14::solve(readInput(inputs::day14::INPUT));
  REQUIRE(part1 == 225810288);
  REQUIRE(part2 == 6752);
}
