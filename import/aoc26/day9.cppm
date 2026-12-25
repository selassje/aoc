export module aoc26.day9;

import std;

export namespace aoc26::day9 {

enum class Tile : std::uint8_t
{
  Obstruction, // #
  Damaged,     // .
  Vertical,    // |
  Horizontal,  // -
  DownRight,   // F
  DownLeft,    // 7
  UpRight,     // L
  UpLeft,      // J
};

// Indexed as input[row][column].
using Input = std::vector<std::vector<Tile>>;

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);

}
