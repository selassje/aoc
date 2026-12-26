#include "day22.hpp"

#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cctype>
#include <cstddef>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

using aoc22::day22::Input;
using aoc22::day22::Instruction;
using aoc22::day22::Tile;
using aoc22::day22::Turn;

namespace {

Tile
parseTile(char c)
{
  switch (c) {
    case ' ':
      return Tile::Void;
    case '.':
      return Tile::Open;
    case '#':
      return Tile::Wall;
    default:
      throw std::runtime_error(std::string("Unexpected tile: ") + c);
  }
}

std::vector<Instruction>
parsePath(const std::string& line)
{
  std::vector<Instruction> path{};
  std::size_t tiles = 0;
  bool hasTiles = false;
  for (const char c : line) {
    if (std::isdigit(static_cast<unsigned char>(c)) != 0) {
      constexpr std::size_t base = 10;
      tiles = (tiles * base) + static_cast<std::size_t>(c - '0');
      hasTiles = true;
      continue;
    }
    if (hasTiles) {
      path.emplace_back(tiles);
      tiles = 0;
      hasTiles = false;
    }
    if (c == 'L') {
      path.emplace_back(Turn::Left);
    } else if (c == 'R') {
      path.emplace_back(Turn::Right);
    } else {
      throw std::runtime_error(std::string("Unexpected instruction: ") + c);
    }
  }
  if (hasTiles) {
    path.emplace_back(tiles);
  }
  return path;
}

// The board, a blank line and the path.
Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  Input input{};
  std::string line{};
  while (std::getline(ifs, line) && !line.empty()) {
    std::vector<Tile> row{};
    for (const char c : line) {
      row.push_back(parseTile(c));
    }
    input.board.push_back(std::move(row));
  }
  if (!std::getline(ifs, line)) {
    throw std::runtime_error("Missing path");
  }
  input.path = parsePath(line);
  return input;
}

}

TEST_CASE("Day22 Parsing", "[Day22]")
{
  const auto input = readInput(inputs::day22::EXAMPLE);
  REQUIRE(input.board.size() == 12);
  REQUIRE(input.board.front().size() == 12);
  REQUIRE(input.board.back().size() == 16);
  REQUIRE(input.board.front().front() == Tile::Void);
  REQUIRE(input.board.front().at(8) == Tile::Open);
  REQUIRE(input.board.front().at(11) == Tile::Wall);

  REQUIRE(input.path.size() == 13);
  REQUIRE(std::get<std::size_t>(input.path.front()) == 10);
  REQUIRE(std::get<Turn>(input.path.at(1)) == Turn::Right);
  REQUIRE(std::get<Turn>(input.path.at(3)) == Turn::Left);
  REQUIRE(std::get<std::size_t>(input.path.back()) == 5);
}

TEST_CASE("Day22 Example", "[Day22]")
{
  const auto input = readInput(inputs::day22::EXAMPLE);
  const auto& [part1, part2] = aoc22::day22::solve(input);
  REQUIRE(part1 == 6032);
  REQUIRE(part2 == 5031);
}

TEST_CASE("Day22 Input Parsing", "[Day22]")
{
  const auto input = readInput(inputs::day22::INPUT);
  REQUIRE(input.board.size() == 200);
  REQUIRE(input.board.front().size() == 150);
  REQUIRE(input.board.back().size() == 50);
  REQUIRE(input.path.size() == 4001);
  REQUIRE(std::get<std::size_t>(input.path.front()) == 31);
  REQUIRE(std::get<Turn>(input.path.at(1)) == Turn::Left);
  REQUIRE(std::get<std::size_t>(input.path.back()) == 33);
}

TEST_CASE("Day22 Input", "[Day22]")
{
  const auto input = readInput(inputs::day22::INPUT);
  const auto& [part1, part2] = aoc22::day22::solve(input);
  REQUIRE(part1 == 149250);
  REQUIRE(part2 == 12462);
}
