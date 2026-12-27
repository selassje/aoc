#include "aoc23/day20.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <string_view>

using aoc23::day20::Input;
using aoc23::day20::Module;
using aoc23::day20::ModuleType;

namespace {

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
    std::istringstream iss{ line };
    std::string arrow{};
    Module module{};
    iss >> module.name >> arrow;
    if (module.name.front() == '%') {
      module.type = ModuleType::FlipFlop;
      module.name.erase(0, 1);
    } else if (module.name.front() == '&') {
      module.type = ModuleType::Conjunction;
      module.name.erase(0, 1);
    }
    std::string destination{};
    while (iss >> destination) {
      if (destination.back() == ',') {
        destination.pop_back();
      }
      module.destinations.push_back(destination);
    }
    input.push_back(module);
  }
  return input;
}

}

TEST_CASE("Aoc23 Day20 Example", "[AoC23_Day20]")
{
  const auto input = readInput(inputs::day20::EXAMPLE);
  const auto& [part1, _] = aoc23::day20::solve(input);
  REQUIRE(part1 == 32000000);
}

TEST_CASE("Aoc23 Day20 Example2", "[AoC23_Day20]")
{
  const auto input = readInput(inputs::day20::EXAMPLE2);
  const auto& [part1, _] = aoc23::day20::solve(input);
  REQUIRE(part1 == 11687500);
}

TEST_CASE("Aoc23 Day20 Input", "[AoC23_Day20]")
{
  const auto input = readInput(inputs::day20::INPUT);
  const auto& [part1, part2] = aoc23::day20::solve(input);
  REQUIRE(part1 == 869395600);
  REQUIRE(part2 == 232605773145467);
}
