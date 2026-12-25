module aoc26.day8;

import std;

using aoc26::day8::Input;
using aoc26::day8::Result;

namespace {

constexpr std::uint64_t PART2_START_OFFSET = 100'000'000'000'000;

std::uint64_t
triangular(std::uint64_t n)
{
  return n * (n + 1) / 2;
}

std::uint64_t
inverseTriangular(std::uint64_t value)
{
  auto n =
    static_cast<std::uint64_t>(std::sqrt(static_cast<double>(2 * value)));
  while (triangular(n) > value) {
    --n;
  }
  while (triangular(n + 1) <= value) {
    ++n;
  }
  return n;
}

char
letterAt(const std::string& seed, std::uint64_t position)
{
  const auto seedLength = static_cast<std::uint64_t>(seed.size());
  while (position >= seedLength) {
    const auto step = inverseTriangular(position - seedLength) + 1;
    const auto offset = position - seedLength - triangular(step - 1);
    position = (2 * step) - 2 - offset;
  }
  return seed.at(position);
}

std::string
passwordAt(const std::string& seed, std::uint64_t start, std::uint64_t length)
{
  return std::views::iota(start - 1, start - 1 + length) |
         std::views::transform([&seed](std::uint64_t position) {
           return letterAt(seed, position);
         }) |
         std::ranges::to<std::string>();
}

}

namespace aoc26::day8 {

Result
solve(const Input& input)
{
  return { .part1 =
             passwordAt(input.seed, input.passwordStart, input.passwordLength),
           .part2 = passwordAt(input.seed,
                               input.passwordStart + PART2_START_OFFSET,
                               input.passwordLength) };
}

}
