
#include "day6.hpp"
#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

using aoc25::day6::Input;
using enum aoc25::day6::Operation;
using inputs::FileReader;

namespace {
auto
readInput(std::string_view path)
{
  Input input{};
  FileReader fileReader{ path };
  std::vector<std::string> lines{};
  while (const auto& line = fileReader.readLine()) {
    if (line->at(0) == '+' || line->at(0) == '*') {
      const auto rawOperations =
        inputs::parseStringDynamic<unsigned char>(*line);
      for (std::size_t i = 0; i < rawOperations.size(); ++i) {
        if (rawOperations.at(i) == '+') {
          input.at(i).operation = Add;
        } else {
          input.at(i).operation = Multiply;
        }
      }
      std::size_t operatorCount = 0;
      for (std::size_t i = 0; i < line->size(); ++i) {
        if (line->at(i) == '+' || line->at(i) == '*') {
          bool foundSpace = false;

          for (const auto& l : lines) {
            if (l.at(i) == ' ') {
              foundSpace = true;
              break;
            }
          }
          if (foundSpace) {
            input.at(operatorCount).alignment = aoc25::day6::Alignment::Right;
          }
          ++operatorCount;
        }
      }
    } else {
      const auto numbers = inputs::parseStringDynamic<std::uint64_t>(*line);
      if (input.empty()) {
        input.resize(numbers.size());
        for (auto& problem : input) {
          problem.alignment = aoc25::day6::Alignment::Left;
        }
      }
      for (std::size_t i = 0; i < numbers.size(); ++i) {
        input.at(i).operands.push_back(numbers.at(i));
      }
      lines.push_back(*line);
    }
  }
  return input;
}
}

TEST_CASE("Aoc25 Day6 Example", "[AoC25_Day6]")
{
  const auto input = readInput(inputs::day6::EXAMPLE);
  const auto [part1, part2] = aoc25::day6::solve(input);
  REQUIRE(part1 == 4277556);
  REQUIRE(part2 == 3263827);
}

TEST_CASE("Aoc25 Day6 Input", "[AoC25_Day6]")
{
  const auto input = readInput(inputs::day6::INPUT);
  const auto [part1, part2] = aoc25::day6::solve(input);
  REQUIRE(part1 == 6725216329103);
  REQUIRE(part2 == 10600728112865);
}