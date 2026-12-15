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
    ++counts.try_emplace(id, 0).first->second;
  }
  return counts;
}

auto
sortedByCount(const Input& input)
{
  const auto counts = countOccurrences(input);
  std::vector<std::pair<std::uint64_t, std::uint64_t>> byCount(counts.begin(),
                                                               counts.end());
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

  const auto part2 =
    byCount.at(0).first * byCount.at(1).first * byCount.at(2).first;
  const auto part1 = byCount.at(count - 1).first * byCount.at(count - 2).first *
                     byCount.at(count - 3).first;

  return { part1, part2 };
}

}
