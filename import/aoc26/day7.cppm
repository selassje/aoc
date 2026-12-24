
export module aoc26.day7;

import std;

export namespace aoc26::day7 {

struct At
{
  std::string location;
  std::uint64_t x;
  std::uint64_t y;
};

struct From
{
  std::string location;
  std::string origin;
  std::int32_t x;
  std::int32_t y;
};

struct Between
{
  std::string location;
  std::string location1;
  std::string location2;
};

using Instruction = std::variant<At, From, Between>;

using Input = std::vector<Instruction>;

struct Coordinates
{
  std::int64_t x;
  std::int64_t y;

  bool operator==(const Coordinates&) const = default;
};

struct Result
{
  Coordinates part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);

}