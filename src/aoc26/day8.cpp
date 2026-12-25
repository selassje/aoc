module aoc26.day8;

import std;

using aoc26::day8::Input;
using aoc26::day8::Result;

namespace aoc26::day8 {

Result
solve(const Input& input)
{
  const auto requiredLength = input.passwordStart + input.passwordLength - 1;
  auto text = input.seed;

  for (std::size_t step = 1; text.size() < requiredLength; ++step) {
    const auto block = text.substr(step - 1, step);
    text.append_range(block | std::views::reverse);
  }

  return { .part1 = text.substr(input.passwordStart - 1, input.passwordLength),
           .part2 = {} };
}

}
