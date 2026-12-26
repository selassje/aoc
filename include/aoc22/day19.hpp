#ifndef AOC22_DAY19_HPP
#define AOC22_DAY19_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

namespace aoc22::day19 {

struct Blueprint
{
  std::uint32_t id;
  std::uint32_t oreRobotOre;
  std::uint32_t clayRobotOre;
  std::uint32_t obsidianRobotOre;
  std::uint32_t obsidianRobotClay;
  std::uint32_t geodeRobotOre;
  std::uint32_t geodeRobotObsidian;
};

using Input = std::vector<Blueprint>;

struct Result
{
  std::size_t part1;
  std::size_t part2;
};

Result
solve(const Input& input);

};

#endif
