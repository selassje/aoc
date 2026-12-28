#ifndef AOC24_DAY24_HPP
#define AOC24_DAY24_HPP

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace aoc24::day24 {

enum class Operation : std::uint8_t
{
  AND,
  OR,
  XOR,
};

struct Gate
{
  std::string lhs;
  Operation operation;
  std::string rhs;
  std::string output;
};

using Wires = std::map<std::string, bool>;

struct Input
{
  Wires wires;
  std::vector<Gate> gates;
};

struct Result
{
  std::uint64_t part1;
  std::string part2;
};

// The number on the wires that start with z.
std::uint64_t
findOutput(const Input& input);

// The names of the wires that have to be swapped so that the gates add the
// numbers on the wires that start with x and y.
std::string
findSwappedWires(const Input& input);

Result
solve(const Input& input);

}

#endif
