#include "aoc23/day12.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

using aoc23::day12::Input;
using aoc23::day12::Row;

namespace {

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
    Row row{};
    iss >> row.springs;
    std::size_t group{};
    while (iss >> group) {
      row.groups.push_back(group);
      iss.ignore();
    }
    input.push_back(row);
  }
  return input;
}

}

TEST_CASE("Aoc23 Day12 Example Rows", "[AoC23_Day12]")
{
  const auto input = readInput(inputs::day12::EXAMPLE);
  std::vector<std::size_t> arrangements{};
  std::vector<std::size_t> unfoldedArrangements{};
  for (const auto& row : input) {
    const auto& [part1, part2] = aoc23::day12::solve({ row });
    arrangements.push_back(part1);
    unfoldedArrangements.push_back(part2);
  }
  REQUIRE(arrangements == std::vector<std::size_t>{ 1, 4, 1, 1, 4, 10 });
  REQUIRE(unfoldedArrangements ==
          std::vector<std::size_t>{ 1, 16384, 1, 16, 2500, 506250 });
}

TEST_CASE("Aoc23 Day12 Example", "[AoC23_Day12]")
{
  const auto input = readInput(inputs::day12::EXAMPLE);
  const auto& [part1, part2] = aoc23::day12::solve(input);
  REQUIRE(part1 == 21);
  REQUIRE(part2 == 525152);
}

TEST_CASE("Aoc23 Day12 Input", "[AoC23_Day12]")
{
  const auto input = readInput(inputs::day12::INPUT);
  const auto& [part1, part2] = aoc23::day12::solve(input);
  REQUIRE(part1 == 7007);
  REQUIRE(part2 == 3476169006222);
}
