#include "aoc23/day15.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace aoc23::day15 {

namespace {

constexpr std::size_t BOX_COUNT = 256;

struct Lens
{
  std::string label;
  std::size_t focalLength;
};

using Box = std::vector<Lens>;
using Boxes = std::array<Box, BOX_COUNT>;

void
perform(const std::string_view step, Boxes& boxes)
{
  const auto operation = step.find_first_of("-=");
  const std::string label{ step.substr(0, operation) };
  auto& box = boxes.at(hash(label));

  if (step.at(operation) == '-') {
    std::erase_if(box, [&](const Lens& lens) { return lens.label == label; });
    return;
  }

  const auto focalLength =
    static_cast<std::size_t>(step.at(operation + 1) - '0');
  const auto lens = std::ranges::find(box, label, &Lens::label);
  if (lens != box.end()) {
    lens->focalLength = focalLength;
  } else {
    box.push_back({ .label = label, .focalLength = focalLength });
  }
}

std::size_t
focusingPower(const Boxes& boxes)
{
  std::size_t power = 0;
  for (std::size_t box = 0; box < boxes.size(); ++box) {
    const auto& lenses = boxes.at(box);
    for (std::size_t slot = 0; slot < lenses.size(); ++slot) {
      power += (box + 1) * (slot + 1) * lenses.at(slot).focalLength;
    }
  }
  return power;
}

}

std::size_t
hash(std::string_view text)
{
  constexpr std::size_t multiplier = 17;
  std::size_t value = 0;
  for (const char c : text) {
    value = (value + static_cast<unsigned char>(c)) * multiplier % BOX_COUNT;
  }
  return value;
}

Result
solve(const Input& input)
{
  std::size_t part1 = 0;
  Boxes boxes{};
  for (const auto& step : input) {
    part1 += hash(step);
    perform(step, boxes);
  }
  return { .part1 = part1, .part2 = focusingPower(boxes) };
}

}
