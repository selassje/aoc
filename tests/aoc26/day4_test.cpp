#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day4;
import std;

using aoc26::day4::Barcode;
using aoc26::day4::Color;
using aoc26::day4::Input;

namespace {

auto
readInput(std::string_view path)
{
  Input input{};

  auto fileReader = inputs::FileReader{ path };
  auto line = fileReader.readLine();
  if (!line) {
    throw std::runtime_error("expected a non-empty input file");
  }
  for (; line; line = fileReader.readLine()) {
    Barcode barcode{};
    for (const auto& c : *line) {
      switch (c) {
        case 'r':
          barcode.push_back(Color::Red);
          break;
        case 'g':
          barcode.push_back(Color::Green);
          break;
        case 'b':
          barcode.push_back(Color::Blue);
          break;
        case 'y':
          barcode.push_back(Color::Yellow);
          break;
        case 'o':
          barcode.push_back(Color::Orange);
          break;
        case 'v':
          barcode.push_back(Color::Violet);
          break;
        case '?':
          barcode.push_back(Color::Unknown);
          break;
        default:
          throw std::runtime_error("Unexpected character in input file: " +
                                   std::string(1, c));
          break;
      }
    }
    input.emplace_back(std::move(barcode));
  }

  return input;
}

TEST_CASE("Aoc26 Day4 Example", "[AoC26_Day4]")
{
  const auto input = readInput(inputs::day4::EXAMPLE);
  const auto [part1, _] = aoc26::day4::solve(input);
  REQUIRE(part1 == 16);
}

TEST_CASE("Aoc26 Day4 Example2", "[AoC26_Day4]")
{
  const auto input = readInput(inputs::day4::EXAMPLE_2);
  const auto [_, part2] = aoc26::day4::solve(input);
  REQUIRE(part2 == 16);
}

TEST_CASE("Aoc26 Day4 Input", "[AoC26_Day4]")
{
  const auto input = readInput(inputs::day4::INPUT);
  const auto [part1, part2] = aoc26::day4::solve(input);
  REQUIRE(part1 == 7928);
  REQUIRE(part2 == 1844);
}

}
