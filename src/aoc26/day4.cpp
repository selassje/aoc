module aoc26.day4;

using aoc26::day4::Color;
using enum aoc26::day4::Color;
using aoc26::day4::Barcode;

namespace {

bool
isCycle(const Barcode& barcode, std::size_t cycleLength)
{
  for (std::size_t start = 0; start < cycleLength; ++start) {
    std::optional<Color> expected;
    for (std::size_t i = start; i < barcode.size(); i += cycleLength) {
      const auto color = barcode.at(i);
      if (color == Unknown) {
        continue;
      }
      if (!expected) {
        expected = color;
      } else if (color != *expected) {
        return false;
      }
    }
  }
  return true;
}

std::uint64_t
minPrintCost(const Barcode& barcode)
{
  for (std::size_t cycleLength = 1; cycleLength < barcode.size();
       ++cycleLength) {
    if (isCycle(barcode, cycleLength)) {
      return cycleLength;
    }
  }
  return barcode.size();
}

}

namespace aoc26::day4 {

Result
solve(const Input& input)
{
  std::uint64_t part1 = 0;
  Barcode combinedBarcode{};
  for (const auto& barcode : input) {
    part1 += minPrintCost(barcode);
    combinedBarcode.append_range(barcode);
  }
  return { part1, minPrintCost(combinedBarcode) };
}

}
