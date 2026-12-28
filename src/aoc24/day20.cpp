#include "aoc24/day20.hpp"

#include <array>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace aoc24::day20 {

namespace {

struct Position
{
  std::size_t row;
  std::size_t column;

  bool operator==(const Position&) const = default;
};

Position
findStart(const Input& input)
{
  for (std::size_t row = 0; row < input.size(); ++row) {
    const auto column = input.at(row).find('S');
    if (column != std::string::npos) {
      return { .row = row, .column = column };
    }
  }
  throw std::invalid_argument("The track has no start");
}

// All positions from the start to the end. There is only a single path, and it
// is surrounded by walls.
std::vector<Position>
findTrack(const Input& input)
{
  std::vector<Position> track{ findStart(input) };
  std::optional<Position> previous{};
  while (input.at(track.back().row).at(track.back().column) != 'E') {
    const Position current = track.back();
    const auto [row, column] = current;
    const std::array neighbours{
      Position{ .row = row - 1, .column = column },
      Position{ .row = row + 1, .column = column },
      Position{ .row = row, .column = column - 1 },
      Position{ .row = row, .column = column + 1 },
    };
    std::size_t count = 0;
    for (const auto& next : neighbours) {
      if (input.at(next.row).at(next.column) != '#' && next != previous) {
        track.push_back(next);
        ++count;
      }
    }
    if (count != 1) {
      throw std::invalid_argument("The track is not a single path");
    }
    previous = current;
  }
  return track;
}

std::size_t
findDistance(const Position& lhs, const Position& rhs)
{
  const auto difference = [](const std::size_t a, const std::size_t b) {
    return a > b ? a - b : b - a;
  };
  return difference(lhs.row, rhs.row) + difference(lhs.column, rhs.column);
}

}

std::size_t
countCheats(const Input& input, const Rules& rules)
{
  const auto [maxDuration, minSaved] = rules;
  const auto track = findTrack(input);
  std::size_t count = 0;
  for (std::size_t start = 0; start < track.size(); ++start) {
    auto end = start + minSaved;
    while (end < track.size()) {
      const auto duration = findDistance(track.at(start), track.at(end));
      if (duration > maxDuration) {
        // The track needs at least this long to come close enough.
        end += duration - maxDuration;
        continue;
      }
      if (end - start >= minSaved + duration) {
        ++count;
      }
      ++end;
    }
  }
  return count;
}

Result
solve(const Input& input)
{
  constexpr Rules oldRules{ .maxDuration = 2, .minSaved = 100 };
  constexpr Rules newRules{ .maxDuration = 20, .minSaved = 100 };
  return {
    .part1 = countCheats(input, oldRules),
    .part2 = countCheats(input, newRules),
  };
}

}
