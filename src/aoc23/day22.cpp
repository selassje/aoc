#include "aoc23/day22.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <optional>
#include <set>
#include <utility>
#include <vector>

namespace aoc23::day22 {

namespace {

// The bricks directly below a brick that hold it, none if it is on the ground.
using Supports = std::set<std::size_t>;

// Drops the bricks and returns the supports of each one, from the lowest brick
// to the highest.
std::vector<Supports>
settle(Input bricks)
{
  std::ranges::sort(
    bricks, {}, [](const Brick& brick) { return brick.first.z; });

  // What a brick falling down a column lands on.
  struct Top
  {
    std::size_t height{};
    std::optional<std::size_t> brick;
  };
  std::map<std::pair<std::size_t, std::size_t>, Top> tops{};

  std::vector<Supports> supports(bricks.size());
  for (std::size_t i = 0; i < bricks.size(); ++i) {
    const auto& [first, last] = bricks.at(i);
    std::size_t height = 0;
    for (std::size_t x = first.x; x <= last.x; ++x) {
      for (std::size_t y = first.y; y <= last.y; ++y) {
        const auto& top = tops[{ x, y }];
        if (top.height > height) {
          height = top.height;
          supports.at(i).clear();
        }
        if (top.height == height && top.brick) {
          supports.at(i).insert(*top.brick);
        }
      }
    }
    const Top newTop{ .height = height + last.z - first.z + 1, .brick = i };
    for (std::size_t x = first.x; x <= last.x; ++x) {
      for (std::size_t y = first.y; y <= last.y; ++y) {
        tops[{ x, y }] = newTop;
      }
    }
  }
  return supports;
}

// The number of other bricks that fall without the given one. A brick can only
// be held by bricks that come before it, so a single pass is enough.
std::size_t
countFalling(const std::vector<Supports>& supports, std::size_t disintegrated)
{
  std::vector<bool> isGone(supports.size(), false);
  isGone.at(disintegrated) = true;
  std::size_t falling = 0;
  for (std::size_t i = disintegrated + 1; i < supports.size(); ++i) {
    const auto& bricks = supports.at(i);
    if (!bricks.empty() && std::ranges::all_of(bricks, [&](std::size_t brick) {
          return isGone.at(brick);
        })) {
      isGone.at(i) = true;
      ++falling;
    }
  }
  return falling;
}

}

Result
solve(const Input& input)
{
  const auto supports = settle(input);
  std::size_t part1 = 0;
  std::size_t part2 = 0;
  for (std::size_t i = 0; i < supports.size(); ++i) {
    const auto falling = countFalling(supports, i);
    if (falling == 0) {
      ++part1;
    }
    part2 += falling;
  }
  return { .part1 = part1, .part2 = part2 };
}

}
