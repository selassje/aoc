export module aoc26.day11;

import std;

export namespace aoc26::day11 {

struct Add
{
  std::int64_t x;
};

struct Subtract
{
  std::int64_t x;
};

using Operation = std::variant<Add, Subtract>;

struct Greater
{
  std::int64_t x;
};

struct Less
{
  std::int64_t x;
};

using Condition = std::variant<Greater, Less>;

struct Instruction
{
  Operation operation;
  std::optional<Condition> condition;
};

using Input = std::vector<Instruction>;

struct Result
{
  std::int64_t part1;
  std::int64_t part2;
};

Result
solve(const Input& input);

}
