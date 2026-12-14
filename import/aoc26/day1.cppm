export module aoc26.day1;

import std;

export namespace aoc26::day1 {

using Input = std::vector<std::uint64_t>;

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);
}
