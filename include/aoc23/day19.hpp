#ifndef AOC23_DAY19_HPP
#define AOC23_DAY19_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace aoc23::day19 {

constexpr std::size_t CATEGORY_COUNT = 4;

// The ratings in the order x, m, a, s.
using Part = std::array<std::uint64_t, CATEGORY_COUNT>;

enum class Comparison : std::uint8_t
{
  Less,
  Greater,
};

struct Condition
{
  std::size_t category;
  Comparison comparison;
  std::uint64_t value;
};

struct Rule
{
  std::optional<Condition> condition;
  std::string target;
};

using Workflow = std::vector<Rule>;

struct Input
{
  std::map<std::string, Workflow> workflows;
  std::vector<Part> parts;
};

struct Result
{
  std::uint64_t part1;
  std::uint64_t part2;
};

Result
solve(const Input& input);

}

#endif
