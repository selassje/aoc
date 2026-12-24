module aoc26.day7;

import std;

using aoc26::day7::At;
using aoc26::day7::Between;
using aoc26::day7::Coordinates;
using aoc26::day7::From;
using aoc26::day7::Input;
using aoc26::day7::Instruction;

namespace {

using LocationsMap = std::unordered_map<std::string, Coordinates>;

auto
getInstruction(const Input& input, std::string location)
{
  const auto it =
    std::ranges::find_if(input, [&location](const auto& instruction) {
      return std::visit(
        [&location](const auto& i) { return i.location == location; },
        instruction);
    });
  if (it == input.end()) {
    throw std::runtime_error("No instruction found for location: " + location);
  }
  return *it;
}

Coordinates
processInstruction(const At& instruction, const LocationsMap& /*locations*/)
{
  const auto [location, x, y] = instruction;
  return { .x = static_cast<std::int64_t>(x),
           .y = static_cast<std::int64_t>(y) };
}

Coordinates
processInstruction(const From& instruction, const LocationsMap& locations)
{
  const auto [location, origin, x, y] = instruction;
  const auto originCoordinates = locations.at(origin);
  return { .x = originCoordinates.x + static_cast<std::int64_t>(x),
           .y = originCoordinates.y + static_cast<std::int64_t>(y) };
}

Coordinates
processInstruction(const Between& instruction, const LocationsMap& locations)
{
  const auto [location, location1, location2] = instruction;
  const auto coordinates1 = locations.at(location1);
  const auto coordinates2 = locations.at(location2);
  return { .x = (coordinates1.x + coordinates2.x) / 2,
           .y = (coordinates1.y + coordinates2.y) / 2 };
}

Coordinates
processInstruction(const Instruction& instruction,
                   const LocationsMap& locations)
{
  return std::visit(
    [&locations](const auto& i) { return processInstruction(i, locations); },
    instruction);
}

using Locations = std::vector<std::string>;

Locations
getDependentLocations(const Instruction& instruction)
{
  Locations locations{};
  std::visit(
    [&locations](const auto& i) {
      using T = std::decay_t<decltype(i)>;
      if constexpr (std::is_same_v<T, From>) {
        locations.emplace_back(i.origin);
      } else if constexpr (std::is_same_v<T, Between>) {
        locations.emplace_back(i.location1);
        locations.emplace_back(i.location2);
      }
    },
    instruction);
  return locations;
}

}
namespace aoc26::day7 {

Result
solve(const Input& input)
{
  LocationsMap locationsMap{};
  std::stack<std::string> locationsToVisit{};
  locationsToVisit.emplace("SHOVEL");

  while (!locationsToVisit.empty()) {
    const auto location = locationsToVisit.top();
    if (locationsMap.contains(location)) {
      locationsToVisit.pop();
      continue;
    }

    const auto instruction = getInstruction(input, location);

    bool allDependentLocationsProcessed = true;
    for (const auto& dependentLocation : getDependentLocations(instruction)) {
      if (!locationsMap.contains(dependentLocation)) {
        locationsToVisit.emplace(dependentLocation);
        allDependentLocationsProcessed = false;
      }
    }

    if (allDependentLocationsProcessed) {
      const auto coordinates = processInstruction(instruction, locationsMap);
      locationsMap.emplace(location, coordinates);
      locationsToVisit.pop();
    }
  }

  const auto shovelCoordinates = locationsMap.at("SHOVEL");
  return { shovelCoordinates, 0 };
}

}
