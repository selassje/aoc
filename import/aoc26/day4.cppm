export module aoc26.day4;

import std;

export namespace aoc26::day4 {

enum class Color : std::uint8_t
{
  Red,
  Green,
  Blue,
  Yellow,
  Orange,
  Violet,
  Unknown,
};

using Barcode = std::vector<Color>;

using Input = std::vector<Barcode>;

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);

}