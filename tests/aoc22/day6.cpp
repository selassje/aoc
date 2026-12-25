#include "day6.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>
#include <fstream>
#include <string>
#include <string_view>

namespace {

std::string
readInput(std::string_view path)
{
  std::ifstream ifs{ path.data() };
  std::string line{};
  std::getline(ifs, line);
  return line;
}

}

TEST_CASE("Day6 Example_1", "[Day6]")
{
  const auto& [part1, part2] =
    aoc22::day6::solve("mjqjpqmgbljsphdztnvjfqwrcgsmlb");
  REQUIRE(part1 == 7);
  REQUIRE(part2 == 19);
}

TEST_CASE("Day6 Example_2", "[Day6]")
{
  const auto& [part1, part2] =
    aoc22::day6::solve("bvwbjplbgvbhsrlpgdmjqwftvncz");
  REQUIRE(part1 == 5);
  REQUIRE(part2 == 23);
}

TEST_CASE("Day6 Example_3", "[Day6]")
{
  const auto& [part1, part2] =
    aoc22::day6::solve("nppdvjthqldpwncqszvftbrmjlhg");
  REQUIRE(part1 == 6);
  REQUIRE(part2 == 23);
}

TEST_CASE("Day6 Example_4", "[Day6]")
{
  const auto& [part1, part2] =
    aoc22::day6::solve("nznrnfrfntjfmvfwmzdfjlvtqnbhcprsg");
  REQUIRE(part1 == 10);
  REQUIRE(part2 == 29);
}

TEST_CASE("Day6 Example_5", "[Day6]")
{
  const auto& [part1, part2] =
    aoc22::day6::solve("zcfzfwzzqfrljwzlrfnpqdbhtmscgvjw");
  REQUIRE(part1 == 11);
  REQUIRE(part2 == 26);
}

TEST_CASE("Day6 Input", "[Day6]")
{
  const auto& [part1, part2] =
    aoc22::day6::solve(readInput(inputs::day6::INPUT));
  REQUIRE(part1 == 1848);
  REQUIRE(part2 == 2308);
}