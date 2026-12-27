#include "aoc23/day22.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>

using aoc23::day22::Input;
using aoc23::day22::Position;

namespace {

Position
readPosition(std::istream& stream)
{
  Position position{};
  char separator{};
  stream >> position.x >> separator >> position.y >> separator >> position.z;
  return position;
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
    const Position end1 = readPosition(iss);
    iss.ignore();
    const Position end2 = readPosition(iss);
    input.push_back({
      .first = { .x = std::min(end1.x, end2.x),
                 .y = std::min(end1.y, end2.y),
                 .z = std::min(end1.z, end2.z), },
      .last = { .x = std::max(end1.x, end2.x),
                .y = std::max(end1.y, end2.y),
                .z = std::max(end1.z, end2.z), },
    });
  }
  return input;
}

}

TEST_CASE("Aoc23 Day22 Example", "[AoC23_Day22]")
{
  const auto input = readInput(inputs::day22::EXAMPLE);
  const auto& [part1, part2] = aoc23::day22::solve(input);
  REQUIRE(input.size() == 7);
  REQUIRE(part1 == 5);
  REQUIRE(part2 == 7);
}

TEST_CASE("Aoc23 Day22 Input", "[AoC23_Day22]")
{
  const auto input = readInput(inputs::day22::INPUT);
  const auto& [part1, part2] = aoc23::day22::solve(input);
  REQUIRE(part1 == 386);
  REQUIRE(part2 == 39933);
}
