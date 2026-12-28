#include "aoc24/day16.hpp"

#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace aoc24::day16 {

namespace {

constexpr std::size_t DIRECTIONS = 4;
constexpr std::size_t STEP_SCORE = 1;
constexpr std::size_t TURN_SCORE = 1000;
constexpr std::size_t UNREACHED = std::numeric_limits<std::size_t>::max();

struct Position
{
  std::size_t row;
  std::size_t column;

  auto operator<=>(const Position&) const = default;
};

// The directions are numbered clockwise, starting with east.
struct State
{
  Position position;
  std::size_t direction;

  auto operator<=>(const State&) const = default;
};

struct Candidate
{
  std::size_t score;
  State state;

  auto operator<=>(const Candidate&) const = default;
};

// The lowest scores of all directions for every tile.
using Scores = std::vector<std::vector<std::array<std::size_t, DIRECTIONS>>>;

Position
findTile(const Input& input, char tile)
{
  for (std::size_t row = 0; row < input.size(); ++row) {
    const auto column = input.at(row).find(tile);
    if (column != std::string::npos) {
      return { .row = row, .column = column };
    }
  }
  throw std::invalid_argument("Missing tile in the maze");
}

// The maze is surrounded by walls, so this never leaves the map.
Position
step(const State& state)
{
  const auto [row, column] = state.position;
  switch (state.direction) {
    case 0:
      return { .row = row, .column = column + 1 };
    case 1:
      return { .row = row + 1, .column = column };
    case 2:
      return { .row = row, .column = column - 1 };
    default:
      return { .row = row - 1, .column = column };
  }
}

// Dijkstra's algorithm.
Scores
findScores(const Input& input)
{
  std::array<std::size_t, DIRECTIONS> unreached{};
  unreached.fill(UNREACHED);
  Scores scores{};
  for (const auto& tiles : input) {
    scores.emplace_back(tiles.size(), unreached);
  }

  std::priority_queue<Candidate, std::vector<Candidate>, std::greater<>>
    queue{};
  const auto visit = [&](const Candidate& candidate) {
    const auto& [position, direction] = candidate.state;
    auto& score = scores.at(position.row).at(position.column).at(direction);
    if (candidate.score < score) {
      score = candidate.score;
      queue.push(candidate);
    }
  };
  visit({
    .score = 0,
    .state = { .position = findTile(input, 'S'), .direction = 0 },
  });
  while (!queue.empty()) {
    const Candidate candidate = queue.top();
    queue.pop();
    const auto& [score, state] = candidate;
    const auto& [position, direction] = state;
    if (score > scores.at(position.row).at(position.column).at(direction)) {
      continue;
    }
    for (const std::size_t turn : { std::size_t{ 1 }, DIRECTIONS - 1 }) {
      visit({
        .score = score + TURN_SCORE,
        .state = { .position = position,
                   .direction = (direction + turn) % DIRECTIONS, },
      });
    }
    const auto next = step(state);
    if (input.at(next.row).at(next.column) != '#') {
      visit({
        .score = score + STEP_SCORE,
        .state = { .position = next, .direction = direction },
      });
    }
  }
  return scores;
}

// Walks all best paths back from the end to the start.
std::size_t
countBestTiles(const Scores& scores, const Position& end)
{
  const auto scoreOf = [&](const State& state) {
    const auto& [position, direction] = state;
    return scores.at(position.row).at(position.column).at(direction);
  };
  std::set<State> visited{};
  std::queue<State> queue{};
  const auto visit = [&](const State& state) {
    if (visited.insert(state).second) {
      queue.push(state);
    }
  };
  const auto best = std::ranges::min(scores.at(end.row).at(end.column));
  for (std::size_t direction = 0; direction < DIRECTIONS; ++direction) {
    const State state{ .position = end, .direction = direction };
    if (scoreOf(state) == best) {
      visit(state);
    }
  }
  while (!queue.empty()) {
    const State state = queue.front();
    queue.pop();
    const auto score = scoreOf(state);
    const auto visitPrevious = [&](const State& previous, std::size_t cost) {
      // Walls are not reached, so their score is never lower.
      const auto previousScore = scoreOf(previous);
      if (previousScore < score && score - previousScore == cost) {
        visit(previous);
      }
    };
    const auto& [position, direction] = state;
    const auto turned = [&](const std::size_t turn) {
      return State{
        .position = position,
        .direction = (direction + turn) % DIRECTIONS,
      };
    };
    visitPrevious(turned(1), TURN_SCORE);
    visitPrevious(turned(DIRECTIONS - 1), TURN_SCORE);
    visitPrevious({ .position = step(turned(2)), .direction = direction },
                  STEP_SCORE);
  }
  std::set<Position> tiles{};
  for (const auto& state : visited) {
    tiles.insert(state.position);
  }
  return tiles.size();
}

}

Result
solve(const Input& input)
{
  const auto scores = findScores(input);
  const auto end = findTile(input, 'E');
  const auto best = std::ranges::min(scores.at(end.row).at(end.column));
  if (best == UNREACHED) {
    throw std::invalid_argument("The end cannot be reached");
  }
  return { .part1 = best, .part2 = countBestTiles(scores, end) };
}

}
