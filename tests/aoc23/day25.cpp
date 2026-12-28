#include "aoc23/day25.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <string_view>

using aoc23::day25::Input;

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
    std::string name{};
    std::getline(iss, name, ':');
    auto& others = input[name];
    std::string other{};
    while (iss >> other) {
      others.push_back(other);
    }
  }
  return input;
}

}

TEST_CASE("Aoc23 Day25 Example", "[AoC23_Day25]")
{
  const auto input = readInput(inputs::day25::EXAMPLE);
  REQUIRE(input.size() == 13);
  REQUIRE(aoc23::day25::solve(input).part1 == 54);
}

TEST_CASE("Aoc23 Day25 Input", "[AoC23_Day25]")
{
  const auto input = readInput(inputs::day25::INPUT);
  REQUIRE(aoc23::day25::solve(input).part1 == 552695);
}
