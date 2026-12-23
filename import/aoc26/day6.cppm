export module aoc26.day6;

import std;

export namespace aoc26::day6 {

struct Light
{
  std::uint64_t id;
  std::vector<std::uint64_t> neighbors;
};

using Input = std::vector<Light>;

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);

}