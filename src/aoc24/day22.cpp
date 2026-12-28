#include "aoc24/day22.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace aoc24::day22 {

std::uint64_t
findNextSecret(std::uint64_t secret)
{
  constexpr std::uint64_t modulus = 16777216;
  constexpr std::uint64_t factor1 = 64;
  constexpr std::uint64_t divisor = 32;
  constexpr std::uint64_t factor2 = 2048;
  secret = (secret ^ (secret * factor1)) % modulus;
  secret = (secret ^ (secret / divisor)) % modulus;
  secret = (secret ^ (secret * factor2)) % modulus;
  return secret;
}

Result
solve(const Input& input)
{
  constexpr std::size_t changes = 2000;
  constexpr std::size_t sequenceLength = 4;
  constexpr std::uint64_t prices = 10;
  // Every change is between -9 and 9. So the last four changes are numbered
  // like a number with four digits in base 19.
  constexpr std::uint64_t base = (2 * prices) - 1;
  constexpr std::uint64_t sequences = base * base * base * base;

  struct Sequence
  {
    std::uint64_t bananas;
    // The last buyer who saw this sequence, counted from 1.
    std::size_t lastBuyer;
  };
  std::vector<Sequence> sales(sequences);
  Result result{};
  std::size_t buyer = 0;
  for (auto secret : input) {
    ++buyer;
    std::uint64_t sequence = 0;
    for (std::size_t change = 1; change <= changes; ++change) {
      const auto previousPrice = secret % prices;
      secret = findNextSecret(secret);
      const auto price = secret % prices;
      const auto digit = price + (prices - 1) - previousPrice;
      sequence = ((sequence * base) + digit) % sequences;
      if (change < sequenceLength) {
        continue;
      }
      // The monkey sells only the first time.
      auto& [bananas, lastBuyer] = sales.at(sequence);
      if (lastBuyer != buyer) {
        lastBuyer = buyer;
        bananas += price;
      }
    }
    result.part1 += secret;
  }
  result.part2 = std::ranges::max(sales, {}, &Sequence::bananas).bananas;
  return result;
}

}
