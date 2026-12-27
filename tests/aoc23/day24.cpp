#include "aoc23/day24.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <string_view>

using aoc23::day24::Input;
using aoc23::day24::Vector;

namespace {

Vector
readVector(std::istream& stream)
{
  Vector vector{};
  char separator{};
  stream >> vector.x >> separator >> vector.y >> separator >> vector.z;
  return vector;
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
    char separator{};
    const Vector position = readVector(iss);
    iss >> separator;
    const Vector velocity = readVector(iss);
    input.push_back({ .position = position, .velocity = velocity });
  }
  return input;
}

}

TEST_CASE("Aoc23 Day24 Example", "[AoC23_Day24]")
{
  const auto input = readInput(inputs::day24::EXAMPLE);
  REQUIRE(aoc23::day24::countCrossings(input, { .min = 7, .max = 27 }) == 2);
  REQUIRE(aoc23::day24::solve(input).part2 == 47);
}

TEST_CASE("Aoc23 Day24 Input", "[AoC23_Day24]")
{
  const auto input = readInput(inputs::day24::INPUT);
  const auto& [part1, part2] = aoc23::day24::solve(input);
  REQUIRE(part1 == 16018);
  REQUIRE(part2 == 1004774995964534);
}
