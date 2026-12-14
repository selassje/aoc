export module aoc26.day2;

import std;

export namespace aoc26::day2 {

using Input = std::string;

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);
}
