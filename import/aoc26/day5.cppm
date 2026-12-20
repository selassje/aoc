
export module aoc26.day5;

import std;

export namespace aoc26::day5 {

struct Append
{
  std::uint64_t value;
};

struct Multiply
{
  std::uint64_t value;
};

struct Divide
{
  std::uint64_t value;
};

struct Replace
{
  std::uint64_t oldValue;
  std::uint64_t newValue;
};

struct Octal
{};

struct Backspace
{};

using Button =
  std::variant<Append, Multiply, Divide, Replace, Octal, Backspace>;

using Input = std::vector<Button>;

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);

}