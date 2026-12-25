export module aoc26.day8;

import std;

export namespace aoc26::day8 {

struct Input
{
  std::string seed;
  std::uint64_t passwordStart; // 1-based, as in the puzzle text
  std::uint64_t passwordLength;
};

struct Result
{
  std::string part1;
  std::string part2;
};

Result
solve(const Input& input);

}
