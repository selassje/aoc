#include "day19.hpp"

#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <ranges>
#include <regex>
#include <stdexcept>
#include <string>
#include <string_view>

using aoc22::day19::Blueprint;
using aoc22::day19::Input;

namespace {

constexpr std::size_t FIELD_COUNT = 7;

Input
readInput(const std::string_view path)
{
  const std::regex blueprintRegex{
    R"(Blueprint (\d+): Each ore robot costs (\d+) ore\. )"
    R"(Each clay robot costs (\d+) ore\. )"
    R"(Each obsidian robot costs (\d+) ore and (\d+) clay\. )"
    R"(Each geode robot costs (\d+) ore and (\d+) obsidian\.)"
  };
  const auto number = [](const std::ssub_match& match) {
    return static_cast<std::uint32_t>(std::stoul(match.str()));
  };

  std::ifstream ifs{ std::string{ path } };
  Input input{};
  std::string line{};
  while (std::getline(ifs, line)) {
    if (line.empty()) {
      continue;
    }
    std::smatch match{};
    if (!std::regex_match(line, match, blueprintRegex)) {
      throw std::runtime_error("Invalid blueprint: " + line);
    }
    std::array<std::uint32_t, FIELD_COUNT> fields{};
    std::ranges::transform(match | std::views::drop(1), fields.begin(), number);
    const auto [id,
                oreRobotOre,
                clayRobotOre,
                obsidianRobotOre,
                obsidianRobotClay,
                geodeRobotOre,
                geodeRobotObsidian] = fields;
    input.push_back({
      .id = id,
      .oreRobotOre = oreRobotOre,
      .clayRobotOre = clayRobotOre,
      .obsidianRobotOre = obsidianRobotOre,
      .obsidianRobotClay = obsidianRobotClay,
      .geodeRobotOre = geodeRobotOre,
      .geodeRobotObsidian = geodeRobotObsidian,
    });
  }
  return input;
}

}

TEST_CASE("Day19 Parsing", "[Day19]")
{
  const auto input = readInput(inputs::day19::EXAMPLE);
  REQUIRE(input.size() == 2);
  const Blueprint& first = input.front();
  REQUIRE(first.id == 1);
  REQUIRE(first.oreRobotOre == 4);
  REQUIRE(first.clayRobotOre == 2);
  REQUIRE(first.obsidianRobotOre == 3);
  REQUIRE(first.obsidianRobotClay == 14);
  REQUIRE(first.geodeRobotOre == 2);
  REQUIRE(first.geodeRobotObsidian == 7);
  REQUIRE(input.back().id == 2);
  REQUIRE(input.back().geodeRobotObsidian == 12);
}

TEST_CASE("Day19 Example", "[Day19]")
{
  const auto input = readInput(inputs::day19::EXAMPLE);
  const auto& [part1, part2] = aoc22::day19::solve(input);
  REQUIRE(part1 == 33);
  REQUIRE(part2 == 56 * 62);
}

TEST_CASE("Day19 Input Parsing", "[Day19]")
{
  const auto input = readInput(inputs::day19::INPUT);
  REQUIRE(input.size() == 30);
  REQUIRE(input.front().id == 1);
  REQUIRE(input.back().id == 30);
}

TEST_CASE("Day19 Input", "[Day19]")
{
  const auto input = readInput(inputs::day19::INPUT);
  const auto& [part1, part2] = aoc22::day19::solve(input);
  REQUIRE(part1 == 1616);
  REQUIRE(part2 == 8990);
}
