#include "day24.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

using aoc24::day24::Gate;
using aoc24::day24::Input;
using aoc24::day24::Operation;

Operation
parseOperation(std::string_view name)
{
  if (name == "AND") {
    return Operation::AND;
  }
  if (name == "OR") {
    return Operation::OR;
  }
  if (name == "XOR") {
    return Operation::XOR;
  }
  throw std::invalid_argument("Unknown operation");
}

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (line->empty()) {
      continue;
    }
    // For example "x00: 1" or "x00 AND y00 -> z00".
    const auto colon = line->find(':');
    if (colon != std::string::npos) {
      input.wires[line->substr(0, colon)] = line->ends_with('1');
      continue;
    }
    std::istringstream iss{ *line };
    Gate gate{};
    std::string operation{};
    std::string arrow{};
    iss >> gate.lhs >> operation >> gate.rhs >> arrow >> gate.output;
    gate.operation = parseOperation(operation);
    input.gates.push_back(gate);
  }
  return input;
}

}

TEST_CASE("Aoc24 Day24 Example1", "[AoC24_Day24]")
{
  const auto input = readInput(inputs::day24::EXAMPLE1);
  REQUIRE(aoc24::day24::findOutput(input) == 4);
}

TEST_CASE("Aoc24 Day24 Example2", "[AoC24_Day24]")
{
  const auto input = readInput(inputs::day24::EXAMPLE2);
  REQUIRE(input.wires.size() == 10);
  REQUIRE(input.gates.size() == 36);
  REQUIRE(aoc24::day24::findOutput(input) == 2024);
}

TEST_CASE("Aoc24 Day24 Input", "[AoC24_Day24]")
{
  const auto [part1, part2] =
    aoc24::day24::solve(readInput(inputs::day24::INPUT));
  REQUIRE(part1 == 56939028423824);
  REQUIRE(part2 == "frn,gmq,vtj,wnf,wtt,z05,z21,z39");
}
