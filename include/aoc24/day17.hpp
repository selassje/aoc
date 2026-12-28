#ifndef AOC24_DAY17_HPP
#define AOC24_DAY17_HPP

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace aoc24::day17 {

struct Registers
{
  std::uint64_t a;
  std::uint64_t b;
  std::uint64_t c;

  bool operator==(const Registers&) const = default;
};

using Numbers = std::vector<std::uint64_t>;

struct Input
{
  Registers registers;
  Numbers program;
};

struct Result
{
  std::string part1;
  // Empty if the program cannot output a copy of itself.
  std::optional<std::uint64_t> part2;
};

// Runs the program until it halts and returns its output.
Numbers
run(const Numbers& program, Registers& registers);

Result
solve(const Input& input);

}

#endif
