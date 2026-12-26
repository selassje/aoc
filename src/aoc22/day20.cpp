#include "aoc22/day20.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <numeric>
#include <ranges>
#include <stdexcept>
#include <vector>

namespace aoc22::day20 {

namespace {

constexpr std::array<std::size_t, 3> COORDINATE_OFFSETS{ 1000, 2000, 3000 };
constexpr std::int64_t DECRYPTION_KEY = 811589153;
constexpr std::size_t DECRYPTION_ROUNDS = 10;

// Mixes the numbers rounds times. Returns the original indices of the
// numbers in their mixed order: values can repeat, indices cannot.
std::vector<std::size_t>
mix(const Input& numbers, std::size_t rounds)
{
  std::vector<std::size_t> order(numbers.size());
  std::ranges::iota(order, std::size_t{ 0 });
  if (numbers.size() < 2) {
    return order;
  }
  // While a number moves, the other size - 1 numbers form the circle.
  const auto others = static_cast<std::int64_t>(numbers.size() - 1);
  for (std::size_t round = 0; round < rounds; ++round) {
    for (std::size_t index = 0; index < numbers.size(); ++index) {
      const auto position = std::ranges::find(order, index);
      const auto from = std::distance(order.begin(), position);
      order.erase(position);
      const auto to = (((from + numbers.at(index)) % others) + others) % others;
      order.insert(order.begin() + to, index);
    }
  }
  return order;
}

std::int64_t
groveCoordinates(const Input& numbers, const std::vector<std::size_t>& order)
{
  const auto zero = std::ranges::find_if(
    order, [&numbers](std::size_t index) { return numbers.at(index) == 0; });
  if (zero == order.end()) {
    throw std::invalid_argument("The file has no 0");
  }
  const auto start =
    static_cast<std::size_t>(std::distance(order.begin(), zero));
  std::int64_t sum = 0;
  for (const std::size_t offset : COORDINATE_OFFSETS) {
    sum += numbers.at(order.at((start + offset) % order.size()));
  }
  return sum;
}

}

Result
solve(const Input& input)
{
  const Input decrypted = input |
                          std::views::transform([](std::int64_t number) {
                            return number * DECRYPTION_KEY;
                          }) |
                          std::ranges::to<std::vector>();
  return {
    .part1 = groveCoordinates(input, mix(input, 1)),
    .part2 = groveCoordinates(decrypted, mix(decrypted, DECRYPTION_ROUNDS)),
  };
}

}
