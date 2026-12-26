#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day11;
import std;

using aoc26::day11::Add;
using aoc26::day11::Condition;
using aoc26::day11::Greater;
using aoc26::day11::Input;
using aoc26::day11::Instruction;
using aoc26::day11::Less;
using aoc26::day11::Operation;
using aoc26::day11::Subtract;

namespace {

std::int64_t
parseNumber(std::string_view text)
{
  std::int64_t value{};
  const auto* const end = std::to_address(text.end());
  const auto result = std::from_chars(text.data(), end, value);
  if (std::make_error_code(result.ec) || result.ptr != end) {
    throw std::runtime_error("Invalid number: " + std::string(text));
  }
  return value;
}

Condition
parseCondition(std::string_view text)
{
  const auto value = parseNumber(text.substr(2));
  if (text.starts_with("< ")) {
    return Less{ value };
  }
  if (text.starts_with("> ")) {
    return Greater{ value };
  }
  throw std::runtime_error("Invalid condition: " + std::string(text));
}

Operation
parseOperation(std::string_view text)
{
  constexpr std::string_view addPrefix = "acc + ";
  constexpr std::string_view subtractSuffix = " - acc";
  if (text.starts_with(addPrefix)) {
    return Add{ parseNumber(text.substr(addPrefix.size())) };
  }
  if (text.ends_with(subtractSuffix)) {
    const auto number = text.substr(0, text.size() - subtractSuffix.size());
    return Subtract{ parseNumber(number) };
  }
  throw std::runtime_error("Invalid operation: " + std::string(text));
}

// "acc = <operation>[ if acc <condition>]"
Instruction
parseInstruction(std::string_view line)
{
  constexpr std::string_view prefix = "acc = ";
  constexpr std::string_view separator = " if acc ";
  if (!line.starts_with(prefix)) {
    throw std::runtime_error("Invalid instruction: " + std::string(line));
  }
  line.remove_prefix(prefix.size());
  const auto split = line.find(separator);
  if (split == std::string_view::npos) {
    return { .operation = parseOperation(line), .condition = std::nullopt };
  }
  return {
    .operation = parseOperation(line.substr(0, split)),
    .condition = parseCondition(line.substr(split + separator.size())),
  };
}

Input
readInput(std::string_view path)
{
  Input input{};
  auto fileReader = inputs::FileReader{ path };
  while (auto line = fileReader.readLine()) {
    if (!line->empty()) {
      input.push_back(parseInstruction(*line));
    }
  }
  return input;
}

}

TEST_CASE("Aoc26 Day11 Parsing", "[AoC26_Day11]")
{
  const auto input = readInput(inputs::day11::EXAMPLE);
  REQUIRE(input.size() == 12);

  const auto& first = input.front();
  REQUIRE(std::get<Add>(first.operation).x == 48);
  REQUIRE(first.condition.transform([](const Condition& condition) {
    return std::get<Less>(condition).x;
  }) == 460);

  const auto& second = input.at(1);
  REQUIRE(std::get<Subtract>(second.operation).x == 1538);
  REQUIRE_FALSE(second.condition.has_value());

  const auto& fifth = input.at(4);
  REQUIRE(std::get<Add>(fifth.operation).x == -8);
  REQUIRE(fifth.condition.transform([](const Condition& condition) {
    return std::get<Greater>(condition).x;
  }) == 1554);

  REQUIRE(std::get<Add>(input.back().operation).x == -359);
}

TEST_CASE("Aoc26 Day11 Example", "[AoC26_Day11]")
{
  const auto [part1, part2] =
    aoc26::day11::solve(readInput(inputs::day11::EXAMPLE));
  REQUIRE(part1 == 3545);
  REQUIRE(part2 == 40);
}

TEST_CASE("Aoc26 Day11 Input Parsing", "[AoC26_Day11]")
{
  const auto input = readInput(inputs::day11::INPUT);
  REQUIRE(input.size() == 172);
  REQUIRE(std::ranges::count_if(input, [](const Instruction& instruction) {
            return instruction.condition.has_value();
          }) == 89);
}

TEST_CASE("Aoc26 Day11 Input", "[AoC26_Day11]")
{
  const auto [part1, part2] =
    aoc26::day11::solve(readInput(inputs::day11::INPUT));
  REQUIRE(part1 == 7647170);
  REQUIRE(part2 == 210288458120528);
}
