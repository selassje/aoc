#include "day22.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace {

using aoc24::day22::Input;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (!line->empty()) {
      input.push_back(std::stoull(*line));
    }
  }
  return input;
}

}

TEST_CASE("Aoc24 Day22 Secrets", "[AoC24_Day22]")
{
  constexpr auto expected = std::to_array<std::uint64_t>({
    15887950,
    16495136,
    527345,
    704524,
    1553684,
    12683156,
    11100544,
    12249484,
    7753432,
    5908254,
  });
  constexpr std::uint64_t initial = 123;
  auto secret = initial;
  for (const auto next : expected) {
    secret = aoc24::day22::findNextSecret(secret);
    REQUIRE(secret == next);
  }
}

TEST_CASE("Aoc24 Day22 Example1", "[AoC24_Day22]")
{
  const auto input = readInput(inputs::day22::EXAMPLE1);
  const auto [part1, part2] = aoc24::day22::solve(input);
  REQUIRE(input.size() == 4);
  REQUIRE(part1 == 37327623);
  REQUIRE(part2 == 24);
}

TEST_CASE("Aoc24 Day22 Example2", "[AoC24_Day22]")
{
  const auto [_, part2] =
    aoc24::day22::solve(readInput(inputs::day22::EXAMPLE2));
  REQUIRE(part2 == 23);
}

TEST_CASE("Aoc24 Day22 Input", "[AoC24_Day22]")
{
  const auto [part1, part2] =
    aoc24::day22::solve(readInput(inputs::day22::INPUT));
  REQUIRE(part1 == 16299144133);
  REQUIRE(part2 == 1896);
}
