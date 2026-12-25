#include "aoc23/day9.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace aoc23::day9 {

namespace {

auto
extrapolate(const Values& originalValues)
{
  using Sequences = Input;
  Sequences sequences{ originalValues };
  auto const isNonZero = [](const Values& values) {
    return std::ranges::find_if_not(
             values, [](const auto& v) { return v == 0; }) == values.end();
  };
  std::size_t size = originalValues.size();
  while (!isNonZero(sequences.back())) {
    sequences.emplace_back(size - 1, 0);
    for (std::size_t i = 0; i < size - 1; ++i) {
      const auto j = sequences.size() - 1;
      sequences.at(j).at(i) =
        sequences.at(j - 1).at(i + 1) - sequences.at(j - 1).at(i);
    }
    --size;
  }
  auto forwardSequences = sequences;
  auto backwardSequences = sequences;

  forwardSequences.back().push_back(0);
  backwardSequences.back().insert(backwardSequences.back().begin(), 0);
  auto i = forwardSequences.size() - 2;
  while (true) {
    forwardSequences.at(i).push_back(forwardSequences.at(i).back() +
                                     forwardSequences.at(i + 1).back());
    backwardSequences.at(i).insert(backwardSequences.at(i).begin(),
                                   backwardSequences.at(i).at(0) -
                                     backwardSequences.at(i + 1).at(0));
    if (i-- == 0) {
      break;
    }
  }

  return std::make_pair(forwardSequences.at(0).back(),
                        backwardSequences.at(0).at(0));
}
}
Result
solve(const Input& input)
{
  std::int64_t part1 = 0;
  std::int64_t part2 = 0;
  for (const auto& values : input) {
    const auto [forward, backward] = extrapolate(values);
    part1 += forward;
    part2 += backward;
  }

  return { part1, part2 };
}

}