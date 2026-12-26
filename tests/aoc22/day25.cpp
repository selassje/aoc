#include "day25.hpp"

#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <string>
#include <string_view>
#include <utility>

using aoc22::day25::Input;

namespace {

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  Input input{};
  std::string line{};
  while (std::getline(ifs, line)) {
    if (!line.empty()) {
      input.push_back(line);
    }
  }
  return input;
}

}

TEST_CASE("Day25 Brochure", "[Day25]")
{
  const std::array<std::pair<std::int64_t, std::string_view>, 15> brochure{
    {
      { 1, "1" },
      { 2, "2" },
      { 3, "1=" },
      { 4, "1-" },
      { 5, "10" },
      { 6, "11" },
      { 7, "12" },
      { 8, "2=" },
      { 9, "2-" },
      { 10, "20" },
      { 15, "1=0" },
      { 20, "1-0" },
      { 2022, "1=11-2" },
      { 12345, "1-0---0" },
      { 314159265, "1121-1110-1=0" },
    },
  };
  for (const auto& [decimal, snafu] : brochure) {
    REQUIRE(aoc22::day25::fromSnafu(snafu) == decimal);
    REQUIRE(aoc22::day25::toSnafu(decimal) == snafu);
  }
}

TEST_CASE("Day25 Zero", "[Day25]")
{
  REQUIRE(aoc22::day25::toSnafu(0) == "0");
  REQUIRE(aoc22::day25::fromSnafu("0") == 0);
}

TEST_CASE("Day25 Example", "[Day25]")
{
  const auto input = readInput(inputs::day25::EXAMPLE);
  REQUIRE(input.size() == 13);
  REQUIRE(aoc22::day25::fromSnafu(input.front()) == 1747);
  REQUIRE(aoc22::day25::solve(input).part1 == "2=-1=0");
}

TEST_CASE("Day25 Input", "[Day25]")
{
  const auto input = readInput(inputs::day25::INPUT);
  REQUIRE(aoc22::day25::solve(input).part1 == "2-20=01--0=0=0=2-120");
}
