#ifndef AOC22_DAY24_HPP
#define AOC22_DAY24_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

namespace aoc22::day24 {

enum class Tile : std::uint8_t
{
  Wall,   // #
  Ground, // .
  Up,     // ^
  Down,   // v
  Left,   // <
  Right,  // >
};

// Indexed as valley[row][column].
using Input = std::vector<std::vector<Tile>>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

};

#endif
