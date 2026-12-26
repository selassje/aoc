#include "aoc22/day25.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace aoc22::day25 {

namespace {

constexpr std::int64_t BASE = 5;

std::int64_t
digitValue(char digit)
{
  switch (digit) {
    case '2':
      return 2;
    case '1':
      return 1;
    case '0':
      return 0;
    case '-':
      return -1;
    case '=':
      return -2;
    default:
      throw std::invalid_argument(std::string("Invalid SNAFU digit: ") + digit);
  }
}

}

std::int64_t
fromSnafu(std::string_view snafu)
{
  std::int64_t number = 0;
  for (const char digit : snafu) {
    number = (number * BASE) + digitValue(digit);
  }
  return number;
}

std::string
toSnafu(std::int64_t number)
{
  if (number < 0) {
    throw std::invalid_argument("Negative numbers are not supported");
  }
  // Digits 3 and 4 become = and - with a carry into the next place.
  constexpr std::string_view digits = "012=-";
  std::string snafu{};
  while (number > 0) {
    const auto remainder = static_cast<std::size_t>(number % BASE);
    snafu.push_back(digits.at(remainder));
    number = (number + 2) / BASE;
  }
  if (snafu.empty()) {
    snafu.push_back('0');
  }
  std::ranges::reverse(snafu);
  return snafu;
}

Result
solve(const Input& input)
{
  std::int64_t total = 0;
  for (const auto& snafu : input) {
    total += fromSnafu(snafu);
  }
  return { .part1 = toSnafu(total) };
}

}
