export module aoc26.day3;

import std;

export namespace aoc26::day3 {

using Row = std::vector<char>;
using Input = std::vector<Row>;

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);
}
