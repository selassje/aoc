#include "day17.hpp"

#include "inputs.hpp"
#include "parsing.hpp"

#include <catch2/catch_test_macros.hpp>

#include <sstream>
#include <string>
#include <string_view>

namespace {

using aoc24::day17::Input;
using aoc24::day17::Numbers;
using aoc24::day17::Registers;

Input
readInput(std::string_view path)
{
  Input input{};
  inputs::FileReader fileReader{ path };
  while (const auto line = fileReader.readLine()) {
    if (line->empty()) {
      continue;
    }
    std::istringstream iss{ line->substr(line->find(':') + 1) };
    if (line->starts_with("Register A")) {
      iss >> input.registers.a;
    } else if (line->starts_with("Register B")) {
      iss >> input.registers.b;
    } else if (line->starts_with("Register C")) {
      iss >> input.registers.c;
    } else {
      std::string number{};
      while (std::getline(iss, number, ',')) {
        input.program.push_back(std::stoull(number));
      }
    }
  }
  return input;
}

}

TEST_CASE("Aoc24 Day17 Instructions", "[AoC24_Day17]")
{
  using aoc24::day17::run;
  constexpr Registers modulo{ .a = 0, .b = 0, .c = 9 };
  constexpr Registers output{ .a = 10, .b = 0, .c = 0 };
  constexpr Registers loop{ .a = 2024, .b = 0, .c = 0 };
  constexpr Registers xorLiteral{ .a = 0, .b = 29, .c = 0 };
  constexpr Registers xorRegister{ .a = 0, .b = 2024, .c = 43690 };

  Registers registers = modulo;
  REQUIRE(run({ 2, 6 }, registers).empty());
  REQUIRE(registers.b == 1);

  registers = output;
  REQUIRE(run({ 5, 0, 5, 1, 5, 4 }, registers) == Numbers{ 0, 1, 2 });

  registers = loop;
  REQUIRE(run({ 0, 1, 5, 4, 3, 0 }, registers) ==
          Numbers{ 4, 2, 5, 6, 7, 7, 7, 7, 3, 1, 0 });
  REQUIRE(registers.a == 0);

  registers = xorLiteral;
  REQUIRE(run({ 1, 7 }, registers).empty());
  REQUIRE(registers.b == 26);

  registers = xorRegister;
  REQUIRE(run({ 4, 0 }, registers).empty());
  REQUIRE(registers.b == 44354);
}

TEST_CASE("Aoc24 Day17 Example1", "[AoC24_Day17]")
{
  const auto [part1, part2] =
    aoc24::day17::solve(readInput(inputs::day17::EXAMPLE1));
  REQUIRE(part1 == "4,6,3,5,6,3,5,2,1,0");
  REQUIRE(!part2.has_value());
}

TEST_CASE("Aoc24 Day17 Example2", "[AoC24_Day17]")
{
  const auto [_, part2] =
    aoc24::day17::solve(readInput(inputs::day17::EXAMPLE2));
  REQUIRE(part2 == 117440);
}

TEST_CASE("Aoc24 Day17 Input", "[AoC24_Day17]")
{
  const auto [part1, part2] =
    aoc24::day17::solve(readInput(inputs::day17::INPUT));
  REQUIRE(part1 == "2,0,4,2,7,0,1,0,3");
  REQUIRE(part2 == 265601188299675);
}
