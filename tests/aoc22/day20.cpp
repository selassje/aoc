#include "day20.hpp"

#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <string>
#include <string_view>

using aoc22::day20::Input;

namespace {

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  Input input{};
  std::string line{};
  while (std::getline(ifs, line)) {
    if (!line.empty()) {
      input.push_back(std::stoll(line));
    }
  }
  return input;
}

}

TEST_CASE("Day20 Parsing", "[Day20]")
{
  const auto input = readInput(inputs::day20::EXAMPLE);
  REQUIRE(input == Input{ 1, 2, -3, 3, -2, 0, 4 });
}

TEST_CASE("Day20 Example", "[Day20]")
{
  const auto input = readInput(inputs::day20::EXAMPLE);
  const auto& [part1, part2] = aoc22::day20::solve(input);
  REQUIRE(part1 == 3);
  REQUIRE(part2 == 1623178306);
}

TEST_CASE("Day20 Input", "[Day20]")
{
  const auto input = readInput(inputs::day20::INPUT);
  REQUIRE(input.size() == 5000);
  const auto& [part1, part2] = aoc22::day20::solve(input);
  REQUIRE(part1 == 7584);
  REQUIRE(part2 == 4907679608191);
}
