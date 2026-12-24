#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

import aoc26.day7;
import std;

using aoc26::day7::At;
using aoc26::day7::Between;
using aoc26::day7::Coordinates;
using aoc26::day7::From;
using aoc26::day7::Input;
using aoc26::day7::Instruction;

namespace {

template<typename T>
T
parseNumber(std::string_view text)
{
  if (text.starts_with('+')) {
    text.remove_prefix(1);
  }
  T value{};
  const auto* const end = std::to_address(text.end());
  const auto result = std::from_chars(text.data(), end, value);
  if (std::make_error_code(result.ec) || result.ptr != end) {
    throw std::runtime_error("Invalid number: " + std::string(text));
  }
  return value;
}

template<typename T>
std::pair<T, T>
parsePair(std::string_view text)
{
  const auto comma = text.find(',');
  if (comma == std::string_view::npos) {
    throw std::runtime_error("Expected 'x,y': " + std::string(text));
  }
  return { parseNumber<T>(text.substr(0, comma)),
           parseNumber<T>(text.substr(comma + 1)) };
}

// True if words has pattern's length and equal words wherever pattern isn't
// empty; empty entries in pattern match any word.
template<std::size_t N>
bool
matches(const std::vector<std::string_view>& words,
        const std::array<std::string_view, N>& pattern)
{
  return words.size() == N &&
         std::ranges::all_of(std::views::zip(words, pattern), [](auto pair) {
           const auto [word, expected] = pair;
           return expected.empty() || word == expected;
         });
}

// Word patterns for the three instruction kinds; "" matches any word.
constexpr std::array<std::string_view, 4> AT{ "", "is", "at", "" };
constexpr std::array<std::string_view, 5> FROM{ "", "is", "", "from", "" };
constexpr std::array<std::string_view, 6> BETWEEN{ "", "is",  "between",
                                                   "", "and", "" };

Instruction
parseInstruction(std::string_view line)
{
  std::vector<std::string_view> words{};
  for (const auto word : line | std::views::split(' ')) {
    words.emplace_back(word);
  }
  const auto location = std::string(words.front());

  if (matches(words, AT)) { // X is at 123,456
    const auto [x, y] = parsePair<std::uint64_t>(words.back());
    return At{ .location = location, .x = x, .y = y };
  }
  if (matches(words, FROM)) { // Y is -2,+8 from X
    const auto [x, y] = parsePair<std::int32_t>(words.at(2));
    return From{
      .location = location, .origin = std::string(words.back()), .x = x, .y = y
    };
  }
  if (matches(words, BETWEEN)) { // Z is between X and Y
    return Between{ .location = location,
                    .location1 = std::string(words.at(3)),
                    .location2 = std::string(words.back()) };
  }
  throw std::runtime_error("Unexpected instruction: " + std::string(line));
}

auto
readInput(std::string_view path)
{
  Input input{};
  auto fileReader = inputs::FileReader{ path };
  while (auto line = fileReader.readLine()) {
    if (!line->empty()) {
      input.push_back(parseInstruction(*line));
    }
  }
  if (input.empty()) {
    throw std::runtime_error("expected at least one instruction in the input");
  }
  return input;
}

}

TEST_CASE("Aoc26 Day7 Parsing", "[AoC26_Day7]")
{
  const auto input = readInput(inputs::day7::EXAMPLE);
  REQUIRE(input.size() == 8);

  const auto& a = std::get<At>(input.at(0));
  REQUIRE(a.location == "A");
  REQUIRE(a.x == 10606);
  REQUIRE(a.y == 13707);

  const auto& b = std::get<From>(input.at(1));
  REQUIRE(b.location == "B");
  REQUIRE(b.origin == "A");
  REQUIRE(b.x == 17);
  REQUIRE(b.y == -161);

  const auto& g = std::get<From>(input.at(4));
  REQUIRE(g.x == 0);
  REQUIRE(g.y == 0);

  const auto& shovel = std::get<Between>(input.at(input.size() - 3));
  REQUIRE(shovel.location == "SHOVEL");
  REQUIRE(shovel.location1 == "F");
  REQUIRE(shovel.location2 == "C");
}

TEST_CASE("Aoc26 Day7 Example", "[AoC26_Day7]")
{
  const auto input = readInput(inputs::day7::EXAMPLE);
  const auto [part1, _] = aoc26::day7::solve(input);
  REQUIRE(part1 == Coordinates{ .x = 10185, .y = 13797 });
}

TEST_CASE("Aoc26 Day7 Input Parsing", "[AoC26_Day7]")
{
  REQUIRE(readInput(inputs::day7::INPUT).size() == 801);
}

TEST_CASE("Aoc26 Day7 Input", "[AoC26_Day7]")
{
  const auto input = readInput(inputs::day7::INPUT);
  const auto [part1, part2] = aoc26::day7::solve(input);
  REQUIRE(part1 == Coordinates{ .x = 17140, .y = 14715 });
  REQUIRE(part2 == Coordinates{ .x = 13744, .y = 12365 });
}
