module aoc26.day11;

import std;

using aoc26::day11::Add;
using aoc26::day11::Condition;
using aoc26::day11::Greater;
using aoc26::day11::Input;
using aoc26::day11::Instruction;
using aoc26::day11::Less;
using aoc26::day11::Operation;
using aoc26::day11::Result;
using aoc26::day11::Subtract;

namespace {

constexpr std::int64_t PI_ITEM_NUMBER = 2026;

bool
holds(const std::optional<Condition>& condition, std::int64_t acc)
{
  if (!condition) {
    return true;
  }
  if (const auto* const less = std::get_if<Less>(&*condition)) {
    return acc < less->x;
  }
  return acc > std::get<Greater>(*condition).x;
}

std::int64_t
execute(const Instruction& instruction, std::int64_t acc)
{
  if (!holds(instruction.condition, acc)) {
    return acc;
  }
  if (const auto* const add = std::get_if<Add>(&instruction.operation)) {
    return acc + add->x;
  }
  return std::get<Subtract>(instruction.operation).x - acc;
}

std::int64_t
run(const Input& program, std::int64_t acc)
{
  return std::ranges::fold_left(
    program, acc, [](std::int64_t value, const Instruction& instruction) {
      return execute(instruction, value);
    });
}

struct Interval
{
  std::int64_t low;
  std::int64_t high;
};

constexpr std::int64_t LOWEST = std::numeric_limits<std::int64_t>::min();
constexpr std::int64_t HIGHEST = std::numeric_limits<std::int64_t>::max();

std::optional<Interval>
intersect(const Interval& first, const Interval& second)
{
  const Interval result{
    .low = std::max(first.low, second.low),
    .high = std::min(first.high, second.high),
  };
  return result.low <= result.high ? std::optional{ result } : std::nullopt;
}

struct Split
{
  Interval accepted;
  std::optional<Interval> rejected;
};

// The values of acc for which the instruction runs, and those for which it
// is skipped.
Split
split(const std::optional<Condition>& condition)
{
  if (!condition) {
    return {
      .accepted = { .low = LOWEST, .high = HIGHEST },
      .rejected = std::nullopt,
    };
  }
  if (const auto* const less = std::get_if<Less>(&*condition)) {
    return {
      .accepted = { .low = LOWEST, .high = less->x - 1 },
      .rejected = Interval{ .low = less->x, .high = HIGHEST },
    };
  }
  const auto threshold = std::get<Greater>(*condition).x;
  return {
    .accepted = { .low = threshold + 1, .high = HIGHEST },
    .rejected = Interval{ .low = LOWEST, .high = threshold },
  };
}

// The values that the operation maps into the interval.
Interval
preimage(const Operation& operation, const Interval& interval)
{
  if (const auto* const add = std::get_if<Add>(&operation)) {
    return { .low = interval.low - add->x, .high = interval.high - add->x };
  }
  const auto x = std::get<Subtract>(operation).x;
  return { .low = x - interval.high, .high = x - interval.low };
}

// Sorts and joins overlapping or adjacent intervals.
std::vector<Interval>
merge(std::vector<Interval> intervals)
{
  std::ranges::sort(intervals, {}, &Interval::low);
  std::vector<Interval> merged{};
  for (const Interval& interval : intervals) {
    if (!merged.empty() && interval.low - 1 <= merged.back().high) {
      merged.back().high = std::max(merged.back().high, interval.high);
    } else {
      merged.push_back(interval);
    }
  }
  return merged;
}

// Every input that the program maps to output, as disjoint intervals: walks
// the program backwards, where each instruction either ran on a value that
// its condition accepts or was skipped on one that it rejects.
std::vector<Interval>
inputsFor(const Input& program, std::int64_t output)
{
  std::vector<Interval> outputs{ { .low = output, .high = output } };
  for (const Instruction& instruction : program | std::views::reverse) {
    const auto [accepted, rejected] = split(instruction.condition);
    std::vector<Interval> inputs{};
    for (const Interval& interval : outputs) {
      if (const auto ran =
            intersect(preimage(instruction.operation, interval), accepted)) {
        inputs.push_back(*ran);
      }
      if (rejected) {
        if (const auto skipped = intersect(interval, *rejected)) {
          inputs.push_back(*skipped);
        }
      }
    }
    outputs = merge(std::move(inputs));
  }
  return outputs;
}

std::int64_t
countInputsFor(const Input& program, std::int64_t output)
{
  return std::ranges::fold_left(
    inputsFor(program, output),
    std::int64_t{ 0 },
    [](std::int64_t count, const Interval& interval) {
      return count + (interval.high - interval.low + 1);
    });
}

}

namespace aoc26::day11 {

Result
solve(const Input& input)
{
  return {
    .part1 = run(input, PI_ITEM_NUMBER),
    .part2 = countInputsFor(input, PI_ITEM_NUMBER),
  };
}

}
