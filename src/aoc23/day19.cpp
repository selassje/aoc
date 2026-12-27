#include "aoc23/day19.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace aoc23::day19 {

namespace {

bool
isMatching(const Part& part, const std::optional<Condition>& condition)
{
  if (!condition) {
    return true;
  }
  const auto rating = part.at(condition->category);
  return condition->comparison == Comparison::Less ? rating < condition->value
                                                   : rating > condition->value;
}

bool
isAccepted(const Part& part, const Input& input)
{
  std::string target = "in";
  while (target != "A" && target != "R") {
    const auto& workflow = input.workflows.at(target);
    // The last rule has no condition, so there always is a match.
    target = std::ranges::find_if(workflow, [&](const Rule& rule) {
               return isMatching(part, rule.condition);
             })->target;
  }
  return target == "A";
}

// Both ends are included, and the range is empty if min is above max.
struct Range
{
  std::uint64_t min;
  std::uint64_t max;
};

using Ranges = std::array<Range, CATEGORY_COUNT>;

std::uint64_t
countCombinations(const Ranges& ranges)
{
  std::uint64_t combinations = 1;
  for (const auto& [min, max] : ranges) {
    combinations *= min <= max ? max - min + 1 : 0;
  }
  return combinations;
}

// Splits off the part of the ranges that matches the condition and leaves the
// rest in place.
Ranges
splitMatching(Ranges& ranges, const Condition& condition)
{
  Ranges matching = ranges;
  auto& matchingRange = matching.at(condition.category);
  auto& otherRange = ranges.at(condition.category);
  if (condition.comparison == Comparison::Less) {
    matchingRange.max = std::min(matchingRange.max, condition.value - 1);
    otherRange.min = std::max(otherRange.min, condition.value);
  } else {
    matchingRange.min = std::max(matchingRange.min, condition.value + 1);
    otherRange.max = std::min(otherRange.max, condition.value);
  }
  return matching;
}

std::uint64_t
countAccepted(const Input& input)
{
  constexpr Range allRatings{ .min = 1, .max = 4000 };
  struct Batch
  {
    std::string target;
    Ranges ranges;
  };

  std::uint64_t accepted = 0;
  Ranges all{};
  all.fill(allRatings);
  std::vector<Batch> batches{ { .target = "in", .ranges = all } };
  while (!batches.empty()) {
    Batch batch = std::move(batches.back());
    batches.pop_back();
    if (batch.target == "A") {
      accepted += countCombinations(batch.ranges);
    }
    if (batch.target == "A" || batch.target == "R" ||
        countCombinations(batch.ranges) == 0) {
      continue;
    }
    for (const auto& [condition, target] : input.workflows.at(batch.target)) {
      batches.push_back({
        .target = target,
        .ranges =
          condition ? splitMatching(batch.ranges, *condition) : batch.ranges,
      });
    }
  }
  return accepted;
}

}

Result
solve(const Input& input)
{
  std::uint64_t part1 = 0;
  for (const auto& part : input.parts) {
    if (isAccepted(part, input)) {
      part1 += std::ranges::fold_left(part, std::uint64_t{ 0 }, std::plus{});
    }
  }
  return { .part1 = part1, .part2 = countAccepted(input) };
}

}
