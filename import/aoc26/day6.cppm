export module aoc26.day6;

import std;

export namespace aoc26::day6 {

struct Light
{
  std::uint64_t id;
  std::vector<std::uint64_t> neighbors;
};

struct Coordinates
{
  std::int64_t x;
  std::int64_t y;

  bool operator==(const Coordinates&) const = default;
};

struct FixedLight
{
  std::uint64_t id;
  Coordinates coordinates;
};

struct Input
{
  std::vector<Light> lights;
  std::array<FixedLight, 3> fixedLights;
  std::uint64_t queriedId;
};

struct Result
{
  std::uint64_t part1;
  Coordinates part2;
};

Result
solve(const Input& input);

}