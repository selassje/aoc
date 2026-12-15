
#include "day7.hpp"
#include "inputs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

using aoc22::day7::Input;
using aoc22::day7::Record;

Input
readInput(const std::string_view path)
{
  Input input{};

  std::vector<std::string> words{};
  auto split = [&words](auto& iss) {
    words.clear();
    std::copy(std::istream_iterator<std::string>(iss),
              std::istream_iterator<std::string>(),
              std::back_inserter(words));
  };

  std::ifstream ifs{ path.data() };
  std::string line{};
  const std::string commandPrefix = "$";
  const std::string lsCommand = "ls";
  const std::string cdCommand = "cd";
  const std::string directoryPrefix = "dir";

  while (std::getline(ifs, line)) {
    Record record{};
    std::istringstream iss{ line };
    split(iss);
    if (words.at(0) == commandPrefix) {
      if (words.at(1) == lsCommand) {
        record = aoc22::day7::List{};
      } else if (words.at(1) == cdCommand) {
        record = aoc22::day7::ChangeDirectory{ .directory = words.at(2) };
      } else {
        std::abort();
      }
    } else if (words.at(0) == directoryPrefix) {
      record = aoc22::day7::Directory{ .name = words.at(1) };
    } else {
      record = aoc22::day7::File{ .name = words.at(1),
                                  .size = std::stoull(words.at(0)) };
    }
    input.push_back(record);
  }
  return input;
}

}

TEST_CASE("Day7 Example", "[Day7]")
{
  const auto input = readInput(inputs::day7::EXAMPLE);
  const auto& [part_1, part_2] = aoc22::day7::solve(input);
  REQUIRE(part_1 == 95437);
  REQUIRE(part_2 == 24933642);
}

TEST_CASE("Day7 Input", "[Day7]")
{
  const auto input = readInput(inputs::day7::INPUT);
  const auto& [part_1, part_2] = aoc22::day7::solve(input);
  REQUIRE(part_1 == 1086293);
  REQUIRE(part_2 == 366028);
}
