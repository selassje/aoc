module;
#include <numeric>
module aoc26.day5;

using aoc26::day5::Button;
using aoc26::day5::Input;

using aoc26::day5::Append;
using aoc26::day5::Backspace;
using aoc26::day5::Divide;
using aoc26::day5::Multiply;
using aoc26::day5::Octal;
using aoc26::day5::Replace;

namespace {

using PressesToValues = std::vector<std::set<std::uint64_t>>;
using ValuesMap = std::map<std::uint64_t, PressesToValues>;

std::uint64_t
pressButton(std::uint64_t value, const Append& button)
{
  if (value == 0) {
    return button.value;
  }
  auto valueStr = std::to_string(value);
  valueStr.append(std::to_string(button.value));
  return std::stoull(valueStr);
}
std::uint64_t
pressButton(std::uint64_t value, const Multiply& button)
{
  return value * button.value;
}

std::uint64_t
pressButton(std::uint64_t value, const Divide& button)
{
  return value / button.value;
}

std::uint64_t
pressButton(std::uint64_t value, const Replace& button)
{
  auto valueStr = std::to_string(value);
  auto oldValueStr = std::to_string(button.oldValue);
  auto newValueStr = std::to_string(button.newValue);

  std::size_t pos = 0;
  while ((pos = valueStr.find(oldValueStr, pos)) != std::string::npos) {
    valueStr.replace(pos, oldValueStr.length(), newValueStr);
    pos += newValueStr.length();
  }
  return std::stoull(valueStr);
}

std::uint64_t
pressButton(std::uint64_t value, const Octal&)
{
  std::string octalStr = std::format("{:o}", value);
  return std::stoull(octalStr);
}
std::uint64_t
pressButton(std::uint64_t value, const Backspace&)
{
  auto valueStr = std::to_string(value);
  if (!valueStr.empty()) {
    valueStr.pop_back();
  }
  return valueStr.empty() ? 0 : std::stoull(valueStr);
}

std::uint64_t
pressButton(std::uint64_t value, const Button& button)
{
  return std::visit([value](const auto& b) { return pressButton(value, b); },
                    button);
}

std::set<std::uint64_t>
getAllPossibleValues(const Input& buttons,
                     std::uint64_t value,
                     std::size_t pressesLeft,
                     ValuesMap& valuesMap)
{
  if (pressesLeft == 0) {
    return { value };
  }

  valuesMap[value].resize(pressesLeft + 1);

  auto getCachedValues =
    [&](std::uint64_t value,
        std::size_t pressesLeft) -> std::set<std::uint64_t> {
    if (auto it = valuesMap.find(value); it != valuesMap.end()) {
      return it->second[pressesLeft];
    }
    return {};
  };
  auto cachedValues = getCachedValues(value, pressesLeft);
  if (!cachedValues.empty()) {
    return cachedValues;
  }

  struct State
  {
    std::uint64_t value;
    std::size_t pressesLeft;
  };

  std::stack<State> states{};
  states.push({ value, pressesLeft });

  while (!states.empty()) {
    const auto [currentValue, currentPressesLeft] = states.top();

    if (currentPressesLeft == 0) {
      states.pop();
      valuesMap[currentValue].resize(currentPressesLeft + 1);
      valuesMap[currentValue][currentPressesLeft].insert(currentValue);
      continue;
    }
    bool allChildrenProcessed = true;
    std::set<std::uint64_t> currentValues{};
    for (const auto& button : buttons) {
      auto newValue = pressButton(currentValue, button);
      if (newValue >= 10000UL) {
        newValue = currentValue;
      }
      valuesMap[newValue].resize(pressesLeft + 1);
      if (valuesMap[newValue][currentPressesLeft - 1].empty()) {
        allChildrenProcessed = false;
        states.push({ newValue, currentPressesLeft - 1 });
      } else {
        currentValues.insert(
          valuesMap[newValue][currentPressesLeft - 1].begin(),
          valuesMap[newValue][currentPressesLeft - 1].end());
      }
    }

    if (allChildrenProcessed) {
      states.pop();
      valuesMap[currentValue].resize(currentPressesLeft + 1);
      valuesMap[currentValue][currentPressesLeft].insert(currentValues.begin(),
                                                         currentValues.end());
    }
  }
  return valuesMap[value][pressesLeft];
}
}

namespace aoc26::day5 {

Result
solve(const Input& input)
{
  ValuesMap valuesMap{};
  auto possibleValues = getAllPossibleValues(input, 0, 3, valuesMap);
  const auto part1 =
    std::accumulate(possibleValues.begin(), possibleValues.end(), 0ULL);
  possibleValues.clear();
  std::size_t currentPresses = 0;
  while (true) {
    ++currentPresses;
    const auto nextPossibleValues =
      getAllPossibleValues(input, 0, currentPresses, valuesMap);
    if (possibleValues.size() != nextPossibleValues.size()) {
      possibleValues = nextPossibleValues;
    } else {
      break;
    }
  }
  const auto part2 =
    std::accumulate(possibleValues.begin(), possibleValues.end(), 0ULL);
  return { part1, part2 };
}
}
