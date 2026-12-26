#ifndef AOC22_DAY22_HPP
#define AOC22_DAY22_HPP

#include <cstddef>
#include <cstdint>
#include <variant>
#include <vector>

namespace aoc22::day22 {

enum class Tile : std::uint8_t
{
  Void, // off the board
  Open, // .
  Wall, // #
};

// Indexed as board[row][column]; rows can differ in length.
using Board = std::vector<std::vector<Tile>>;

enum class Turn : std::uint8_t
{
  Left,
  Right,
};

// Either a number of tiles to move forward or a turn.
using Instruction = std::variant<std::size_t, Turn>;

struct Input
{
  Board board;
  std::vector<Instruction> path;
};

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

};

#endif
