module aoc26.day5;

using aoc26::day5::Button;

using aoc26::day5::Append;
using aoc26::day5::Divide;
using aoc26::day5::Multiply;
using aoc26::day5::Octal;
using aoc26::day5::Replace;
using aoc26::day5::Backspace;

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
  auto oldValueStr = std::to_string(button.oldValue);
  auto newValueStr = std::to_string(button.newValue);

  std::size_t pos = 0;
  while ((pos = valueStr.find(oldValueStr, pos)) != std::string::npos) {
    valueStr.replace(pos, oldValueStr.length(), newValueStr);
    pos += newValueStr.length();
  }
  return std::stoull(valueStr);
}

std::uint64_t pressButton(std::uint64_t value, const Octal&)
{
  std::string octalStr = std::format("{:o}", value);
  return std::stoull(octalStr);
}
std::uint64_t pressButton(std::uint64_t value, const Backspace&)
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
  return std::visit([value](const auto& b) { return pressButton(value, b); }, button);
}
}

namespace aoc26::day5 {

Result
solve(const Input& input)
{
  pressButton(0,input[0]);
  return {};
}

}
