#include "day23.hpp"

#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>

using aoc22::day23::Input;

namespace {

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  Input input{};
  std::string line{};
  std::int32_t row = 0;
  while (std::getline(ifs, line)) {
    std::int32_t col = 0;
    for (const char c : line) {
      if (c == '#') {
        input.push_back({ .row = row, .col = col });
      } else if (c != '.') {
        throw std::runtime_error(std::string("Unexpected tile: ") + c);
      }
      ++col;
    }
    ++row;
  }
  return input;
}

}

TEST_CASE("Day23 Parsing", "[Day23]")
{
  const auto input = readInput(inputs::day23::EXAMPLE);
  REQUIRE(input.size() == 22);
  REQUIRE(input.front().row == 0);
  REQUIRE(input.front().col == 4);
  REQUIRE(input.back().row == 6);
  REQUIRE(input.back().col == 4);
}

TEST_CASE("Day23 Example", "[Day23]")
{
  const auto input = readInput(inputs::day23::EXAMPLE);
  const auto& [part1, part2] = aoc22::day23::solve(input);
  REQUIRE(part1 == 110);
  REQUIRE(part2 == 20);
}

TEST_CASE("Day23 Input Parsing", "[Day23]")
{
  const auto input = readInput(inputs::day23::INPUT);
  REQUIRE(input.size() == 2750);
}

TEST_CASE("Day23 Input", "[Day23]")
{
  const auto input = readInput(inputs::day23::INPUT);
  const auto& [part1, part2] = aoc22::day23::solve(input);
  REQUIRE(part1 == 4138);
  REQUIRE(part2 == 1010);
}
