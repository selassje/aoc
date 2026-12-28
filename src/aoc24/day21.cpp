#include "aoc24/day21.hpp"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc24::day21 {

namespace {

constexpr char ACTIVATE = 'A';
constexpr char GAP = ' ';

struct Position
{
  std::size_t row;
  std::size_t column;
};

using Keypad = std::map<char, Position>;

// The presses needed to move from the first button to the second and push it.
using Costs = std::map<std::pair<char, char>, std::size_t>;

Keypad
createKeypad(const std::vector<std::string_view>& rows)
{
  Keypad keypad{};
  for (std::size_t row = 0; row < rows.size(); ++row) {
    for (std::size_t column = 0; column < rows.at(row).size(); ++column) {
      keypad[rows.at(row).at(column)] = { .row = row, .column = column };
    }
  }
  return keypad;
}

std::size_t
findCost(std::string_view buttons, const Costs& costs)
{
  std::size_t cost = 0;
  char previous = ACTIVATE;
  for (const auto button : buttons) {
    cost += costs.at({ previous, button });
    previous = button;
  }
  return cost;
}

// Moving in one direction at a time is best, as pushing the same button again
// takes a single press. That leaves two ways, with a turn in different corners.
std::vector<std::string>
findSequences(const Keypad& keypad, const std::pair<char, char>& buttons)
{
  const Position from = keypad.at(buttons.first);
  const Position to = keypad.at(buttons.second);
  const Position gap = keypad.at(GAP);
  const auto repeat = [](const char button, const std::size_t count) {
    return std::string(count, button);
  };
  const auto vertical = from.row > to.row ? repeat('^', from.row - to.row)
                                          : repeat('v', to.row - from.row);
  const auto horizontal = from.column > to.column
                            ? repeat('<', from.column - to.column)
                            : repeat('>', to.column - from.column);
  std::vector<std::string> sequences{};
  if (from.row != gap.row || to.column != gap.column) {
    sequences.push_back(horizontal + vertical + ACTIVATE);
  }
  if (to.row != gap.row || from.column != gap.column) {
    sequences.push_back(vertical + horizontal + ACTIVATE);
  }
  return sequences;
}

// The costs for a keypad that is used by a robot, given the costs for the
// directional keypad that controls the robot.
Costs
findCosts(const Keypad& keypad, const Costs& controlCosts)
{
  Costs costs{};
  for (const auto from : std::views::keys(keypad)) {
    for (const auto to : std::views::keys(keypad)) {
      if (from == GAP || to == GAP) {
        continue;
      }
      auto best = std::numeric_limits<std::size_t>::max();
      for (const auto& sequence : findSequences(keypad, { from, to })) {
        best = std::min(best, findCost(sequence, controlCosts));
      }
      costs[{ from, to }] = best;
    }
  }
  return costs;
}

}

std::size_t
countPresses(const std::string& code, std::size_t robots)
{
  const auto numeric = createKeypad({ "789", "456", "123", " 0A" });
  const auto directional = createKeypad({ " ^A", "<v>" });
  Costs costs{};
  for (const auto from : std::views::keys(directional)) {
    for (const auto to : std::views::keys(directional)) {
      costs[{ from, to }] = 1;
    }
  }
  for (std::size_t robot = 0; robot < robots; ++robot) {
    costs = findCosts(directional, costs);
  }
  return findCost(code, findCosts(numeric, costs));
}

Result
solve(const Input& input)
{
  constexpr std::size_t robots1 = 2;
  constexpr std::size_t robots2 = 25;
  Result result{};
  for (const auto& code : input) {
    // The letter at the end is ignored.
    const std::size_t number = std::stoull(code);
    result.part1 += countPresses(code, robots1) * number;
    result.part2 += countPresses(code, robots2) * number;
  }
  return result;
}

}
