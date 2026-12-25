#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day8;
import std;

using aoc26::day8::Input;

namespace {

std::uint64_t
parseNumber(std::string_view text)
{
  std::uint64_t value{};
  const auto* const end = std::to_address(text.end());
  const auto result = std::from_chars(text.data(), end, value);
  if (std::make_error_code(result.ec) || result.ptr != end) {
    throw std::runtime_error("Invalid number: " + std::string(text));
  }
  return value;
}

// Returns the text after "<key>: " on the next line.
std::string
readField(inputs::FileReader& fileReader, std::string_view key)
{
  const auto line = fileReader.readLine();
  if (!line) {
    throw std::runtime_error("Missing field: " + std::string(key));
  }
  const auto prefix = std::string(key) + ": ";
  if (!line->starts_with(prefix)) {
    throw std::runtime_error("Expected '" + prefix + "', got: " + *line);
  }
  return line->substr(prefix.size());
}

Input
readInput(std::string_view path)
{
  auto fileReader = inputs::FileReader{ path };
  auto seed = readField(fileReader, "Seed");
  const auto start = parseNumber(readField(fileReader, "Password start"));
  const auto length = parseNumber(readField(fileReader, "Password length"));
  return Input{ .seed = std::move(seed),
                .passwordStart = start,
                .passwordLength = length };
}

}

TEST_CASE("Aoc26 Day8 Parsing", "[AoC26_Day8]")
{
  const auto input = readInput(inputs::day8::EXAMPLE);
  REQUIRE(input.seed == "abcde");
  REQUIRE(input.passwordStart == 60);
  REQUIRE(input.passwordLength == 8);
}

TEST_CASE("Aoc26 Day8 Example", "[AoC26_Day8]")
{
  const auto input = readInput(inputs::day8::EXAMPLE);
  const auto [part1, part2] = aoc26::day8::solve(input);
  REQUIRE(part1 == "dceacbed");
  REQUIRE(part2 == "edebcaac");
}

TEST_CASE("Aoc26 Day8 Input Parsing", "[AoC26_Day8]")
{
  const auto input = readInput(inputs::day8::INPUT);
  REQUIRE(input.seed == "ntrhmspb");
  REQUIRE(input.passwordStart == 1383);
  REQUIRE(input.passwordLength == 16);
}

TEST_CASE("Aoc26 Day8 Input", "[AoC26_Day8]")
{
  const auto input = readInput(inputs::day8::INPUT);
  const auto [part1, part2] = aoc26::day8::solve(input);
  REQUIRE(part1 == "hnnrsmtrnbhrpsmh");
  REQUIRE(part2 == "shmtrnbpprhmtbps");
}
