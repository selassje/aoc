module aoc26.day1;

import std;

using aoc26::day1::Input;
using aoc26::day1::Result;

namespace {

auto
countOccurrences(const Input& input)
{
  std::map<std::uint64_t, std::uint64_t> counts{};
  for (const auto id : input) {
    ++counts[id];
  }
  return counts;
}

auto
sortedByCount(const Input& input)
{
  const auto counts = countOccurrences(input);
  auto byCount = counts | std::views::transform([](const auto& entry) {
                   return std::pair{ entry.first, entry.second };
                 }) |
                 std::ranges::to<std::vector>();
  std::ranges::sort(
    byCount, std::less{}, [](const auto& entry) { return entry.second; });
  return byCount;
}

}

namespace aoc26::day1 {

Result
solve(const Input& input)
{
  const auto byCount = sortedByCount(input);
  const auto count = byCount.size();

  const auto part2 = byCount[0].first * byCount[1].first * byCount[2].first;
  const auto part1 = byCount[count - 1].first * byCount[count - 2].first *
                     byCount[count - 3].first;

  return { part1, part2 };
}

}
