#include "day21.hpp"

#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <fstream>
#include <regex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>

using aoc22::day21::Input;
using aoc22::day21::Monkey;
using aoc22::day21::Operation;
using aoc22::day21::Operator;

namespace {

Operator
parseOperator(const std::string& text)
{
  if (text == "+") {
    return Operator::Add;
  }
  if (text == "-") {
    return Operator::Subtract;
  }
  if (text == "*") {
    return Operator::Multiply;
  }
  if (text == "/") {
    return Operator::Divide;
  }
  throw std::runtime_error("Invalid operator: " + text);
}

Input
readInput(const std::string_view path)
{
  const std::regex numberRegex{ R"((\w+): (-?\d+))" };
  const std::regex operationRegex{ R"((\w+): (\w+) ([-+*/]) (\w+))" };

  std::ifstream ifs{ std::string{ path } };
  Input input{};
  std::string line{};
  while (std::getline(ifs, line)) {
    if (line.empty()) {
      continue;
    }
    std::smatch match{};
    if (std::regex_match(line, match, numberRegex)) {
      input.push_back(
        { .name = match.str(1), .job = std::stoll(match.str(2)) });
    } else if (std::regex_match(line, match, operationRegex)) {
      input.push_back({
        .name = match.str(1),
        .job =
          Operation{
            .left = match.str(2),
            .op = parseOperator(match.str(3)),
            .right = match.str(4),
          },
      });
    } else {
      throw std::runtime_error("Invalid monkey: " + line);
    }
  }
  return input;
}

}

TEST_CASE("Day21 Parsing", "[Day21]")
{
  const auto input = readInput(inputs::day21::EXAMPLE);
  REQUIRE(input.size() == 15);

  const Monkey& root = input.front();
  REQUIRE(root.name == "root");
  const auto* const operation = std::get_if<Operation>(&root.job);
  REQUIRE(operation != nullptr);
  REQUIRE(operation->left == "pppw");
  REQUIRE(operation->op == Operator::Add);
  REQUIRE(operation->right == "sjmn");

  const Monkey& dbpl = input.at(1);
  REQUIRE(dbpl.name == "dbpl");
  REQUIRE(std::get<std::int64_t>(dbpl.job) == 5);

  REQUIRE(input.back().name == "hmdt");
  REQUIRE(std::get<std::int64_t>(input.back().job) == 32);
}

TEST_CASE("Day21 Example", "[Day21]")
{
  const auto input = readInput(inputs::day21::EXAMPLE);
  const auto& [part1, part2] = aoc22::day21::solve(input);
  REQUIRE(part1 == 152);
  REQUIRE(part2 == 301);
}

TEST_CASE("Day21 Input", "[Day21]")
{
  const auto input = readInput(inputs::day21::INPUT);
  const auto& [part1, part2] = aoc22::day21::solve(input);
  REQUIRE(part1 == 21208142603224);
  REQUIRE(part2 == 3882224466191);
}
