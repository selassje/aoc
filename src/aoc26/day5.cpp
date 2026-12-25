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
  auto const oldValueStr = std::to_string(button.oldValue);
  auto const newValueStr = std::to_string(button.newValue);

  std::size_t pos = 0;
  while ((pos = valueStr.find(oldValueStr, pos)) != std::string::npos) {
    valueStr.replace(pos, oldValueStr.length(), newValueStr);
    pos += newValueStr.length();
  }
  return std::stoull(valueStr);
}

std::uint64_t
pressButton(std::uint64_t value, const Octal& /*button*/)
{
  std::string octalStr = std::format("{:o}", value);
  return std::stoull(octalStr);
}
std::uint64_t
pressButton(std::uint64_t value, const Backspace& /*button*/)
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

std::uint64_t
sumReachableInThreePresses(const Input& buttons)
{
  constexpr std::size_t maxPresses = 3;
  std::set<std::uint64_t> reachable{ 0 };
  std::set<std::uint64_t> frontier{ 0 };
  for (std::size_t presses = 0; presses < maxPresses; ++presses) {
    std::set<std::uint64_t> next{};
    for (const auto value : frontier) {
      for (const auto& button : buttons) {
        next.insert(pressButton(value, button));
      }
    }
    reachable.insert(next.begin(), next.end());
    frontier = std::move(next);
  }
  return std::ranges::fold_left(reachable, std::uint64_t{ 0 }, std::plus{});
}

std::uint64_t
sumReachableOnFourDigitScreen(const Input& buttons)
{
  constexpr std::uint64_t limit = 10000;
  std::bitset<limit> seen{};
  std::vector<std::uint64_t> todo{ 0 };
  seen.set(0);
  std::uint64_t sum = 0;
  while (!todo.empty()) {
    const auto value = todo.back();
    todo.pop_back();
    sum += value;
    for (const auto& button : buttons) {
      const auto next = pressButton(value, button);
      if (next < limit && !seen.test(next)) {
        seen.set(next);
        todo.push_back(next);
      }
    }
  }
  return sum;
}

}

namespace aoc26::day5 {

Result
solve(const Input& input)
{
  return {
    sumReachableInThreePresses(input),
    sumReachableOnFourDigitScreen(input),
  };
}

}
