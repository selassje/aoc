#ifndef AOC22_DAY21_HPP
#define AOC22_DAY21_HPP

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

namespace aoc22::day21 {

enum class Operator : std::uint8_t
{
  Add,
  Subtract,
  Multiply,
  Divide,
};

struct Operation
{
  std::string left;
  Operator op;
  std::string right;
};

struct Monkey
{
  std::string name;
  // Either the number the monkey yells or the operation it waits on.
  std::variant<std::int64_t, Operation> job;
};

using Input = std::vector<Monkey>;

struct Result
{
  std::int64_t part1;
  std::int64_t part2;
};

Result
solve(const Input& input);

};

#endif
