export module aoc26.day10;

import std;

export namespace aoc26::day10 {

enum class Tile : std::uint8_t
{
  Crystal, // #
  Path,    // .
  Robot,   // @ (robots always start on a path)
  Shelter, // S
};

// Indexed as region[row][column].
using Region = std::vector<std::vector<Tile>>;
using Input = std::vector<Region>;

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);

}
