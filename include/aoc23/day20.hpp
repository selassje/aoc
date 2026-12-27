#ifndef AOC23_DAY20_HPP
#define AOC23_DAY20_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace aoc23::day20 {

enum class ModuleType : std::uint8_t
{
  Broadcaster,
  FlipFlop,
  Conjunction,
};

struct Module
{
  ModuleType type;
  std::string name;
  std::vector<std::string> destinations;
};

using Input = std::vector<Module>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

}

#endif
