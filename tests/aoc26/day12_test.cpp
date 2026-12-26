#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day12;
import std;

using aoc26::day12::Input;
using aoc26::day12::Room;
using aoc26::day12::Tile;

namespace {

Tile
parseTile(char c)
{
  switch (c) {
    case '#':
      return Tile::Wall;
    case '.':
      return Tile::Empty;
    default:
      throw std::runtime_error(std::string("Unexpected tile: ") + c);
  }
}

// Room "<name>":, a blank line, the recursive diagram, a blank line and the
// mundane diagram; both diagrams are square and of the same size.
Input
readInput(std::string_view path)
{
  constexpr std::string_view prefix = "Room \"";
  constexpr std::string_view suffix = "\":";

  Input input{};
  std::vector<std::string> diagrams{};
  const auto finishRoom = [&] {
    if (input.empty()) {
      return;
    }
    const std::size_t size = diagrams.size() / 2;
    if (size == 0 || diagrams.size() != 2 * size) {
      throw std::runtime_error("Invalid room diagrams");
    }
    Room& room = input.back();
    room.recursive.assign(diagrams.begin(),
                          diagrams.begin() + static_cast<std::ptrdiff_t>(size));
    room.mundane = diagrams | std::views::drop(size) |
                   std::views::transform([](const std::string& line) {
                     return line | std::views::transform(parseTile) |
                            std::ranges::to<std::vector>();
                   }) |
                   std::ranges::to<std::vector>();
    diagrams.clear();
  };

  auto fileReader = inputs::FileReader{ path };
  while (auto line = fileReader.readLine()) {
    if (line->starts_with(prefix)) {
      if (!line->ends_with(suffix) ||
          line->size() != prefix.size() + 1 + suffix.size()) {
        throw std::runtime_error("Invalid room header: " + *line);
      }
      finishRoom();
      input.push_back(
        { .name = line->at(prefix.size()), .recursive = {}, .mundane = {} });
    } else if (!line->empty()) {
      diagrams.push_back(std::move(*line));
    }
  }
  finishRoom();
  return input;
}

}

TEST_CASE("Aoc26 Day12 Parsing", "[AoC26_Day12]")
{
  const auto input = readInput(inputs::day12::EXAMPLE);
  REQUIRE(input.size() == 4);
  REQUIRE(input.front().name == 'T');
  REQUIRE(input.back().name == '2');

  const Room& first = input.front();
  REQUIRE(first.recursive.size() == 5);
  REQUIRE(first.recursive.front() == "92tt9");
  REQUIRE(first.recursive.back() == "99t9t");
  REQUIRE(first.mundane.size() == 5);
  REQUIRE(first.mundane.at(0).at(0) == Tile::Wall);
  REQUIRE(first.mundane.at(0).at(2) == Tile::Empty);
  REQUIRE(first.mundane.at(2).at(0) == Tile::Empty);
  REQUIRE(first.mundane.at(2).at(2) == Tile::Wall);

  REQUIRE(input.back().recursive.at(2) == "222t2");
}

TEST_CASE("Aoc26 Day12 Example", "[AoC26_Day12]")
{
  const auto input = readInput(inputs::day12::EXAMPLE);
  REQUIRE(aoc26::day12::fewestSteps(input, 0) == 40);
  REQUIRE(aoc26::day12::solve(input).part1 == 19472200);
}

TEST_CASE("Aoc26 Day12 Input Parsing", "[AoC26_Day12]")
{
  const auto input = readInput(inputs::day12::INPUT);
  REQUIRE(input.size() == 36);
  REQUIRE(std::ranges::contains(input, 'T', &Room::name));
  REQUIRE(std::ranges::all_of(input, [](const Room& room) {
    return room.recursive.size() == 19 && room.mundane.size() == 19 &&
           std::ranges::all_of(
             room.recursive,
             [](const auto& row) { return row.size() == 19; }) &&
           std::ranges::all_of(
             room.mundane, [](const auto& row) { return row.size() == 19; });
  }));
}

TEST_CASE("Aoc26 Day12 Input", "[AoC26_Day12]")
{
  const auto input = readInput(inputs::day12::INPUT);
  REQUIRE(aoc26::day12::fewestSteps(input, 0) == 1200);
  REQUIRE(aoc26::day12::fewestSteps(input, 1) == 39410);
  REQUIRE(aoc26::day12::solve(input).part1 == 1024195337132224);
}
