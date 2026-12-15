#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day3;
import std;

using aoc26::day3::Input;

namespace {

auto
toInput(const std::vector<std::string_view>& rows)
{
  Input input{};
  for (const auto& row : rows) {
    input.emplace_back(row.begin(), row.end());
  }
  return input;
}

auto
readInput(std::string_view path)
{
  Input input{};
  auto fileReader = inputs::FileReader{ path };
  while (auto line = fileReader.readLine()) {
    input.emplace_back(line->begin(), line->end());
  }
  return input;
}
}

TEST_CASE("Aoc26 Day3 Example OneSquare1", "[AoC26_Day3]")
{
  const auto input = toInput({ "#...#", ".....", ".....", ".....", "#...#" });
  const auto [part1, _] = aoc26::day3::solve(input);
  REQUIRE(part1 == 1);
}

TEST_CASE("Aoc26 Day3 Example OneSquare2", "[AoC26_Day3]")
{
  const auto input = toInput({ ".#..#", ".....", ".....", ".#..#", "....." });
  const auto [part1, _] = aoc26::day3::solve(input);
  REQUIRE(part1 == 1);
}

TEST_CASE("Aoc26 Day3 Example OneSquare3", "[AoC26_Day3]")
{
  const auto input = toInput({ ".....", ".....", ".##..", ".##..", "....." });
  const auto [part1, _] = aoc26::day3::solve(input);
  REQUIRE(part1 == 1);
}

TEST_CASE("Aoc26 Day3 Example OneSquare4", "[AoC26_Day3]")
{
  const auto input = toInput({ "#.###", ".##.#", "##.##", ".#.#.", ".##.#" });
  const auto [part1, part2] = aoc26::day3::solve(input);
  REQUIRE(part1 == 1);
  REQUIRE(part2 == 5);
}

TEST_CASE("Aoc26 Day3 Example TwoSquares1", "[AoC26_Day3]")
{
  const auto input = toInput({ "#..#", ".##.", ".##.", "#..#" });
  const auto [part1, _] = aoc26::day3::solve(input);
  REQUIRE(part1 == 2);
}

TEST_CASE("Aoc26 Day3 Example TwoSquares2", "[AoC26_Day3]")
{
  const auto input = toInput({ "#...#", ".....", "..#.#", ".....", "#.#.#" });
  const auto [part1, _] = aoc26::day3::solve(input);
  REQUIRE(part1 == 2);
}

TEST_CASE("Aoc26 Day3 Example TwoSquares3", "[AoC26_Day3]")
{
  const auto input = toInput({ "#...#..",
                               ".......",
                               "..#...#",
                               ".......",
                               "#...#..",
                               ".......",
                               "..#...#" });
  const auto [part1, _] = aoc26::day3::solve(input);
  REQUIRE(part1 == 2);
}

TEST_CASE("Aoc26 Day3 Example TwoSquares4", "[AoC26_Day3]")
{
  const auto input = toInput({ ".##..", ".##.#", ".....", "#.##.", "..##." });
  const auto [part1, _] = aoc26::day3::solve(input);
  REQUIRE(part1 == 2);
}

TEST_CASE("Aoc26 Day3 Example FiveSquares", "[AoC26_Day3]")
{
  const auto input = toInput({ "#.#.#", ".....", "#.#.#", ".....", "#.#.#" });
  const auto [part1, _] = aoc26::day3::solve(input);
  REQUIRE(part1 == 5);
}

TEST_CASE("Aoc26 Day3 Example ThirtyOneNinetySixSquares", "[AoC26_Day3]")
{
  const auto input = toInput({ "#####", "#####", "#####", "#####", "#####" });
  const auto [part1, _] = aoc26::day3::solve(input);
  REQUIRE(part1 == 30);
}

TEST_CASE("Aoc26 Day3 Example Rotated OneSquare1", "[AoC26_Day3]")
{
  const auto input = toInput({ "#...#", ".....", ".....", ".....", "#...#" });
  const auto [_, part2] = aoc26::day3::solve(input);
  REQUIRE(part2 == 1);
}

TEST_CASE("Aoc26 Day3 Example Rotated OneSquare2", "[AoC26_Day3]")
{
  const auto input = toInput({ ".#...", "....#", ".....", "#....", "...#." });
  const auto [_, part2] = aoc26::day3::solve(input);
  REQUIRE(part2 == 1);
}

TEST_CASE("Aoc26 Day3 Example Rotated OneSquare3", "[AoC26_Day3]")
{
  const auto input = toInput({ "..#..", ".....", "#...#", ".....", "..#.." });
  const auto [_, part2] = aoc26::day3::solve(input);
  REQUIRE(part2 == 1);
}

TEST_CASE("Aoc26 Day3 Example Rotated OneSquare4", "[AoC26_Day3]")
{
  const auto input = toInput({ "....#..",
                               ".......",
                               "#......",
                               ".......",
                               "......#",
                               ".......",
                               "..#...." });
  const auto [_, part2] = aoc26::day3::solve(input);
  REQUIRE(part2 == 1);
}

TEST_CASE("Aoc26 Day3 Example Rotated SixSquares1", "[AoC26_Day3]")
{
  const auto input = toInput({ "#..#..#",
                               ".......",
                               ".......",
                               "#..#..#",
                               ".......",
                               ".......",
                               "#..#..#" });
  const auto [_, part2] = aoc26::day3::solve(input);
  REQUIRE(part2 == 6);
}

TEST_CASE("Aoc26 Day3 Example Rotated SixSquares2", "[AoC26_Day3]")
{
  const auto input = toInput({ "..#....",
                               "....#..",
                               ".#....#",
                               "...#...",
                               "#....#.",
                               "..#....",
                               "....#.." });
  const auto [_, part2] = aoc26::day3::solve(input);
  REQUIRE(part2 == 6);
}

TEST_CASE("Aoc26 Day3 Example Rotated OneNinetySixSquares", "[AoC26_Day3]")
{
  const auto input = toInput({ "#######",
                               "#######",
                               "#######",
                               "#######",
                               "#######",
                               "#######",
                               "#######" });
  const auto [_, part2] = aoc26::day3::solve(input);
  REQUIRE(part2 == 196);
}

TEST_CASE("Aoc26 Day3 Input", "[AoC26_Day3]")
{
  const auto input = readInput(inputs::day3::INPUT);
  const auto [part1, part2] = aoc26::day3::solve(input);
  REQUIRE(part1 == 285);
  REQUIRE(part2 == 912);
}
