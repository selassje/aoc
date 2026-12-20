module aoc26.day4;

using aoc26::day4::Color;
using enum aoc26::day4::Color;
using aoc26::day4::Barcode;

namespace {

bool
isCycle(const Barcode& barcode, std::size_t cycleLength)
{

  const auto barcodeLength = barcode.size();
  const auto maxCyclesCount = (barcodeLength / cycleLength) + 1;

  for (std::size_t colorIndex = 0; colorIndex < cycleLength; ++colorIndex) {
    std::optional<Color> firstNonUnkownColor{ std::nullopt };
    for (std::size_t cycleIndex = 0; cycleIndex < maxCyclesCount;
         ++cycleIndex) {
      const auto barcodeIndex = (cycleIndex * cycleLength) + colorIndex;
      if (barcodeIndex >= barcodeLength) {
        break;
      }
      const auto& barcodeColor = barcode[barcodeIndex];
      if (firstNonUnkownColor) {
        if (barcodeColor != Unknown && barcodeColor != *firstNonUnkownColor) {
          return false;
        }
      } else {
        if (barcodeColor != Unknown) {
          firstNonUnkownColor = barcodeColor;
        }
      }
    }
  }
  return true;
}
/*
bool
isCycle(const Barcode& barcode, const Barcode& cycle)
{
  const auto cycleLength = cycle.size();
  const auto barcodeLength = barcode.size();
  const auto cycleCount = barcodeLength / cycleLength;

  for (std::size_t cycleIndex = 0; cycleIndex < cycleCount; ++cycleIndex) {
    const auto cycleStart = barcode.begin() + cycleIndex * cycleLength;
    const auto cycleEnd = cycleStart + cycleLength;
    if (!std::equal(cycleStart,
                    cycleEnd,
                    cycleIndex.begin(),
                    cycleIndex.end(),
                    [](const Color& a, const Color& b) {
                      return a == b || a == Unknown || b == Unknown;
                    })) {
      return false;
    }
  }

  return true;
}
*/
std::uint64_t
minPrintCost(const aoc26::day4::Barcode& barcode)
{
  const auto length = barcode.size();
  const auto unknownCount =
    static_cast<decltype(length)>(std::ranges::count(barcode, Unknown));
  if (unknownCount >= length - 1) {
    return 1;
  }
  for (std::size_t cycleLength = 1; cycleLength < length ; ++cycleLength) {
    if (isCycle(barcode, cycleLength)) {
      return cycleLength;
    }
  }
  return length;
}

}

namespace aoc26::day4 {

Result
solve(const Input& input)
{
  Result result{};
  std::uint64_t part1 = 0;
  for (const auto& barcode : input) {
    const auto minCost = minPrintCost(barcode);
    part1 += minCost;
  }
  return { part1, 0 };
};

}