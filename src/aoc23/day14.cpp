#include "aoc23/day14.hpp"

#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace aoc23::day14 {

namespace {

using Platform = Input;

constexpr char ROUND = 'O';
constexpr char CUBE = '#';

void
tiltNorth(Platform& platform)
{
  for (std::size_t x = 0; x < platform.front().size(); ++x) {
    std::size_t free = 0;
    for (std::size_t y = 0; y < platform.size(); ++y) {
      const auto rock = platform.at(y).at(x);
      if (rock == CUBE) {
        free = y + 1;
      } else if (rock == ROUND) {
        std::swap(platform.at(y).at(x), platform.at(free).at(x));
        ++free;
      }
    }
  }
}

Platform
rotateClockwise(const Platform& platform)
{
  const auto height = platform.size();
  Platform rotated(platform.front().size(), std::string(height, ' '));
  for (std::size_t y = 0; y < height; ++y) {
    for (std::size_t x = 0; x < platform.at(y).size(); ++x) {
      rotated.at(x).at(height - 1 - y) = platform.at(y).at(x);
    }
  }
  return rotated;
}

// Turning the platform clockwise brings the next direction to the north, and
// back to where it started after all four.
void
spin(Platform& platform)
{
  constexpr std::size_t directions = 4;
  for (std::size_t i = 0; i < directions; ++i) {
    tiltNorth(platform);
    platform = rotateClockwise(platform);
  }
}

std::size_t
northLoad(const Platform& platform)
{
  std::size_t load = 0;
  for (std::size_t y = 0; y < platform.size(); ++y) {
    for (const auto rock : platform.at(y)) {
      if (rock == ROUND) {
        load += platform.size() - y;
      }
    }
  }
  return load;
}

// The platforms start to repeat long before the last cycle, so its load is
// looked up among the ones already seen.
std::size_t
northLoadAfterSpins(Platform platform, std::size_t cycles)
{
  std::map<Platform, std::size_t> seen{};
  std::vector<std::size_t> loads{};
  for (std::size_t cycle = 0; cycle < cycles; ++cycle) {
    const auto [it, isNew] = seen.try_emplace(platform, cycle);
    if (!isNew) {
      const auto first = it->second;
      const auto period = cycle - first;
      return loads.at(first + ((cycles - first) % period));
    }
    loads.push_back(northLoad(platform));
    spin(platform);
  }
  return northLoad(platform);
}

}

Result
solve(const Input& input)
{
  auto platform = input;
  tiltNorth(platform);
  constexpr std::size_t cycles = 1'000'000'000;
  return {
    .part1 = northLoad(platform),
    .part2 = northLoadAfterSpins(input, cycles),
  };
}

}
