#include "day18.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <sstream>
#include <string_view>

namespace {

using aoc24::day18::Input;
using aoc24::day18::Position;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (line->empty()) {
      continue;
    }
    std::istringstream iss{ *line };
    Position position{};
    char comma{};
    iss >> position.x >> comma >> position.y;
    input.push_back(position);
  }
  return input;
}

}

TEST_CASE("Aoc24 Day18 Example", "[AoC24_Day18]")
{
  const auto input = readInput(inputs::day18::EXAMPLE);
  const auto [part1, part2] =
    aoc24::day18::solve(input, { .size = 7, .fallen = 12 });
  REQUIRE(input.size() == 25);
  REQUIRE(part1 == 22);
  REQUIRE(part2 == "6,1");
}

TEST_CASE("Aoc24 Day18 Input", "[AoC24_Day18]")
{
  const auto [part1, part2] =
    aoc24::day18::solve(readInput(inputs::day18::INPUT), aoc24::day18::MEMORY);
  REQUIRE(part1 == 454);
  REQUIRE(part2 == "8,51");
}
