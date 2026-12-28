#include "day23.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string_view>

namespace {

using aoc24::day23::Input;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (!line->empty()) {
      const auto dash = line->find('-');
      input.emplace_back(line->substr(0, dash), line->substr(dash + 1));
    }
  }
  return input;
}

}

TEST_CASE("Aoc24 Day23 Example", "[AoC24_Day23]")
{
  const auto input = readInput(inputs::day23::EXAMPLE);
  const auto [part1, part2] = aoc24::day23::solve(input);
  REQUIRE(input.size() == 32);
  REQUIRE(part1 == 7);
  REQUIRE(part2 == "co,de,ka,ta");
}

TEST_CASE("Aoc24 Day23 Input", "[AoC24_Day23]")
{
  const auto [part1, part2] =
    aoc24::day23::solve(readInput(inputs::day23::INPUT));
  REQUIRE(part1 == 1173);
  REQUIRE(part2 == "cm,de,ez,gv,hg,iy,or,pw,qu,rs,sn,uc,wq");
}
