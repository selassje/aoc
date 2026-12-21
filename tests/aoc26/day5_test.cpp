#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day5;
import std;

using aoc26::day5::Append;
using aoc26::day5::Backspace;
using aoc26::day5::Button;
using aoc26::day5::Divide;
using aoc26::day5::Input;
using aoc26::day5::Multiply;
using aoc26::day5::Octal;
using aoc26::day5::Replace;

namespace {

std::uint64_t
parseNumber(std::string_view text)
{
  std::uint64_t value{};
  const auto* const end = std::to_address(text.end());
  const auto result = std::from_chars(text.data(), end, value);
  if (std::make_error_code(result.ec) || result.ptr != end) {
    throw std::runtime_error("Invalid number in button: " + std::string(text));
  }
  return value;
}

Button
parseButton(std::string_view token)
{
  if (token.size() < 3 || token.front() != '[' || token.back() != ']') {
    throw std::runtime_error("Invalid button: " + std::string(token));
  }
  const auto label = token.substr(1, token.size() - 2);

  if (label == "oct") {
    return Octal{};
  }
  if (label == "bksp") {
    return Backspace{};
  }
  if (label.starts_with('*')) {
    return Multiply{ parseNumber(label.substr(1)) };
  }
  if (label.starts_with('/')) {
    return Divide{ parseNumber(label.substr(1)) };
  }
  if (const auto arrow = label.find("->"); arrow != std::string_view::npos) {
    return Replace{ parseNumber(label.substr(0, arrow)),
                    parseNumber(label.substr(arrow + 2)) };
  }
  return Append{ parseNumber(label) };
}

auto
readInput(std::string_view path)
{
  Input input{};
  auto fileReader = inputs::FileReader{ path };
  std::istringstream stream{ fileReader.read() };
  std::string token{};
  while (stream >> token) {
    input.push_back(parseButton(token));
  }
  if (input.empty()) {
    throw std::runtime_error("expected at least one button in the input file");
  }
  return input;
}

}

TEST_CASE("Aoc26 Day5 Parsing", "[AoC26_Day5]")
{
  const auto input = readInput(inputs::day5::EXAMPLE);
  REQUIRE(input.size() == 6);
  REQUIRE(std::get<Append>(input.at(0)).value == 9);
  REQUIRE(std::get<Multiply>(input.at(1)).value == 9);
  REQUIRE(std::get<Divide>(input.at(2)).value == 2);
  REQUIRE(std::get<Replace>(input.at(3)).oldValue == 1);
  REQUIRE(std::get<Replace>(input.at(3)).newValue == 9);
  REQUIRE(std::holds_alternative<Octal>(input.at(4)));
  REQUIRE(std::holds_alternative<Backspace>(input.at(5)));
}

TEST_CASE("Aoc26 Day5 Example", "[AoC26_Day5]")
{
  const auto input = readInput(inputs::day5::EXAMPLE);
  const auto [part1, part2] = aoc26::day5::solve(input);
  REQUIRE(part1 == 4268);
  REQUIRE(part2 == 35332647);
}

TEST_CASE("Aoc26 Day5 Input", "[AoC26_Day5]")
{
  const auto input = readInput(inputs::day5::INPUT);
  const auto [part1, part2] = aoc26::day5::solve(input);
  REQUIRE(part1 == 19872);
  REQUIRE(part2 == 38115539);
}
