#include "day13.hpp"

#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <string>
#include <string_view>

using aoc22::day13::Input;
using aoc22::day13::Pair;

namespace {

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ path.data() };
  Input input{};
  Pair pair{};

  bool nextLineIsFirst = true;
  std::string line{};
  while (std::getline(ifs, line)) {
    if (!line.empty()) {
      if (nextLineIsFirst) {
        pair.first = line;
      } else {
        pair.second = line;
        input.push_back(pair);
      }
      nextLineIsFirst = !nextLineIsFirst;
    }
  }
  return input;
}
}
TEST_CASE("Day13 Example", "[Day13]")
{
  const auto input = readInput(inputs::day13::EXAMPLE);
  const auto& [part1, part2] = aoc22::day13::solve(input);
  REQUIRE(part1 == 13);
  REQUIRE(part2 == 140);
}

TEST_CASE("Day13 Input", "[Day13]")
{
  const auto input = readInput(inputs::day13::INPUT);
  const auto& [part1, part2] = aoc22::day13::solve(input);
  REQUIRE(part1 == 5555);
  REQUIRE(part2 == 22852);
}
