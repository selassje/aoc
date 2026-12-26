export module aoc26.day12;

import std;

export namespace aoc26::day12 {

enum class Tile : std::uint8_t
{
  Wall,  // #
  Empty, // .
};

struct Room
{
  char name;
  // Recursive mode: room names, indexed as recursive[row][column].
  std::vector<std::string> recursive;
  // Mundane mode, indexed as mundane[row][column].
  std::vector<std::vector<Tile>> mundane;
};

using Input = std::vector<Room>;

struct Result
{
  std::uint64_t part1;
};

// Fewest steps across the workshop: a recursive room T expanded the given
// number of times, then every room deployed in mundane mode.
std::uint64_t
fewestSteps(const Input& input, std::size_t expansions);

Result
solve(const Input& input);

}
