module aoc26.day6;

import aoc.matrix;

using aoc26::day6::Coordinates;
using aoc26::day6::FixedLight;

namespace {
using LightsMap = std::unordered_map<std::uint64_t, std::vector<std::uint64_t>>;

auto
findLight(const LightsMap& lightsMap,
          std::uint64_t from,
          const std::unordered_set<std::uint64_t>& placed,
          std::size_t totalNeighbours)
{
  for (const auto id : lightsMap.at(from)) {
    if (!placed.contains(id) && lightsMap.at(id).size() == totalNeighbours) {
      return id;
    }
  }
  throw std::runtime_error("no next border light");
}

// One of the 8 ways to rotate or flip a square grid:
// x' = xx * x + xy * y, y' = yx * x + yy * y.
struct Orientation
{
  std::int64_t xx;
  std::int64_t xy;
  std::int64_t yx;
  std::int64_t yy;
};

constexpr std::array<Orientation, 8> ORIENTATIONS{
  {
    { .xx = 1, .xy = 0, .yx = 0, .yy = 1 },
    { .xx = 0, .xy = -1, .yx = 1, .yy = 0 },
    { .xx = -1, .xy = 0, .yx = 0, .yy = -1 },
    { .xx = 0, .xy = 1, .yx = -1, .yy = 0 },
    { .xx = 1, .xy = 0, .yx = 0, .yy = -1 },
    { .xx = -1, .xy = 0, .yx = 0, .yy = 1 },
    { .xx = 0, .xy = 1, .yx = 1, .yy = 0 },
    { .xx = 0, .xy = -1, .yx = -1, .yy = 0 },
  },
};

Coordinates
orient(const Orientation& orientation, Coordinates point)
{
  return {
    .x = (orientation.xx * point.x) + (orientation.xy * point.y),
    .y = (orientation.yx * point.x) + (orientation.yy * point.y),
  };
}

Coordinates
offset(Coordinates point, Coordinates origin)
{
  return { .x = point.x - origin.x, .y = point.y - origin.y };
}

// The positive whole-number scale s with target == s * step, if any.
std::optional<std::int64_t>
scaleOf(Coordinates step, Coordinates target)
{
  std::optional<std::int64_t> scale{};
  for (const auto& [from, to] :
       { std::pair{ step.x, target.x }, std::pair{ step.y, target.y } }) {
    if (from == 0) {
      if (to != 0) {
        return std::nullopt;
      }
      continue;
    }
    if (to % from != 0 || to / from <= 0 || (scale && *scale != to / from)) {
      return std::nullopt;
    }
    scale = to / from;
  }
  return scale;
}

// Maps grid positions to the coordinates that line up the fixed lights.
struct Placement
{
  Orientation orientation;
  std::int64_t scale;
  Coordinates gridOrigin;
  Coordinates origin;

  [[nodiscard]] Coordinates place(Coordinates gridPosition) const
  {
    const auto step = orient(orientation, offset(gridPosition, gridOrigin));
    return {
      .x = origin.x + (scale * step.x),
      .y = origin.y + (scale * step.y),
    };
  }
};

Placement
findPlacement(
  const std::unordered_map<std::uint64_t, Coordinates>& gridPositions,
  const std::array<FixedLight, 3>& fixedLights)
{
  const auto& [first, second, third] = fixedLights;
  const auto gridOrigin = gridPositions.at(first.id);
  std::optional<Placement> placement{};
  for (const auto& orientation : ORIENTATIONS) {
    const auto scale = scaleOf(
      orient(orientation, offset(gridPositions.at(second.id), gridOrigin)),
      offset(second.coordinates, first.coordinates));
    const auto otherScale = scaleOf(
      orient(orientation, offset(gridPositions.at(third.id), gridOrigin)),
      offset(third.coordinates, first.coordinates));
    if (!scale || scale != otherScale) {
      continue;
    }
    if (placement) {
      throw std::runtime_error("fixed lights allow more than one orientation");
    }
    placement = Placement{
      .orientation = orientation,
      .scale = *scale,
      .gridOrigin = gridOrigin,
      .origin = first.coordinates,
    };
  }
  if (!placement) {
    throw std::runtime_error("no rotation or flip lines up the fixed lights");
  }
  return *placement;
}

}

namespace aoc26::day6 {

Result
solve(const Input& input)
{
  std::set<std::uint64_t> allIds;
  LightsMap lightsMap;
  for (const auto& light : input.lights) {
    auto& ownNeighbors = lightsMap.try_emplace(light.id).first->second;
    ownNeighbors.insert(
      ownNeighbors.end(), light.neighbors.begin(), light.neighbors.end());
    allIds.insert(light.id);
    for (const auto neighbor : light.neighbors) {
      lightsMap.try_emplace(neighbor).first->second.push_back(light.id);
      allIds.insert(neighbor);
    }
  }

  const auto sideLength = static_cast<std::size_t>(std::sqrt(allIds.size()));

  aoc::matrix::Matrix<std::uint64_t> grid(
    aoc::matrix::Dimension{ sideLength, sideLength }, 0);

  grid[0, 0] = std::ranges::find_if(lightsMap, [](const auto& entry) {
                 return entry.second.size() == 2;
               })->first;

  const auto last = sideLength - 1;
  const auto isCorner = [last](std::size_t cx, std::size_t cy) {
    return (cx == 0 || cx == last) && (cy == 0 || cy == last);
  };
  std::unordered_set<std::uint64_t> placed{ grid[0, 0] };
  std::size_t x = 0;
  std::size_t y = 0;
  for (std::size_t step = 1; step < 4 * last; ++step) {
    const auto currentId = grid[x, y];
    if (y == 0 && x < last) {
      ++x;
    } else if (x == last && y < last) {
      ++y;
    } else if (y == last && x > 0) {
      --x;
    } else {
      --y;
    }
    grid[x, y] =
      findLight(lightsMap, currentId, placed, isCorner(x, y) ? 2 : 3);
    placed.insert(grid[x, y]);
  }

  for (std::size_t row = 1; row < last; ++row) {
    for (std::size_t column = 1; column < last; ++column) {
      // Everything around the light above is placed except this cell.
      const auto above = grid[column, row - 1];
      grid[column, row] = findLight(lightsMap, above, placed, 4);
      placed.insert(grid[column, row]);
    }
  }

  const auto part1 = grid[sideLength / 2, sideLength / 2];

  std::unordered_map<std::uint64_t, Coordinates> gridPositions{};
  for (std::size_t row = 0; row < sideLength; ++row) {
    for (std::size_t column = 0; column < sideLength; ++column) {
      gridPositions.emplace(grid[column, row],
                            Coordinates{
                              .x = static_cast<std::int64_t>(column),
                              .y = static_cast<std::int64_t>(row),
                            });
    }
  }
  const auto placement = findPlacement(gridPositions, input.fixedLights);
  const auto part2 = placement.place(gridPositions.at(input.queriedId));

  return { part1, part2 };
}

}
