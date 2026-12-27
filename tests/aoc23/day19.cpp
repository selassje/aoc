#include "aoc23/day19.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <ios>
#include <limits>
#include <sstream>
#include <string>
#include <string_view>

using aoc23::day19::Comparison;
using aoc23::day19::Condition;
using aoc23::day19::Input;
using aoc23::day19::Part;
using aoc23::day19::Rule;
using aoc23::day19::Workflow;

namespace {

// For example "a<2006:qkq" or "rfg".
Rule
parseRule(const std::string& text)
{
  const auto colon = text.find(':');
  if (colon == std::string::npos) {
    return { .condition = {}, .target = text };
  }
  const Condition condition{
    .category = std::string_view{ "xmas" }.find(text.at(0)),
    .comparison = text.at(1) == '<' ? Comparison::Less : Comparison::Greater,
    .value = std::stoull(text.substr(2, colon - 2)),
  };
  return { .condition = condition, .target = text.substr(colon + 1) };
}

// The rules without the braces around them.
Workflow
parseWorkflow(const std::string& text)
{
  Workflow workflow{};
  std::istringstream iss{ text };
  std::string rule{};
  while (std::getline(iss, rule, ',')) {
    workflow.push_back(parseRule(rule));
  }
  return workflow;
}

Part
parsePart(const std::string& text)
{
  Part part{};
  std::istringstream iss{ text };
  for (auto& rating : part) {
    iss.ignore(std::numeric_limits<std::streamsize>::max(), '=');
    iss >> rating;
  }
  return part;
}

Input
readInput(const std::string_view path)
{
  std::ifstream ifs{ std::string{ path } };
  std::string line{};
  Input input{};
  while (std::getline(ifs, line)) {
    if (line.empty()) {
      continue;
    }
    const auto brace = line.find('{');
    if (brace == 0) {
      input.parts.push_back(parsePart(line));
    } else {
      const auto rules = line.substr(brace + 1, line.size() - brace - 2);
      input.workflows.emplace(line.substr(0, brace), parseWorkflow(rules));
    }
  }
  return input;
}

}

TEST_CASE("Aoc23 Day19 Example", "[AoC23_Day19]")
{
  const auto input = readInput(inputs::day19::EXAMPLE);
  const auto& [part1, part2] = aoc23::day19::solve(input);
  REQUIRE(input.workflows.size() == 11);
  REQUIRE(input.parts.size() == 5);
  REQUIRE(part1 == 19114);
  REQUIRE(part2 == 167409079868000);
}

TEST_CASE("Aoc23 Day19 Input", "[AoC23_Day19]")
{
  const auto input = readInput(inputs::day19::INPUT);
  const auto& [part1, part2] = aoc23::day19::solve(input);
  REQUIRE(part1 == 406849);
  REQUIRE(part2 == 138625360533574);
}
