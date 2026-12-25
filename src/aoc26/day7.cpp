module aoc26.day7;

import std;
import aoc.rational;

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
  return {
    .x = static_cast<std::int64_t>(x),
    .y = static_cast<std::int64_t>(y),
  };
}

Coordinates
processInstruction(const From& instruction, const LocationsMap& locations)
{
  const auto [location, origin, x, y] = instruction;
  const auto originCoordinates = locations.at(origin);
  return {
    .x = originCoordinates.x + static_cast<std::int64_t>(x),
    .y = originCoordinates.y + static_cast<std::int64_t>(y),
  };
}

Coordinates
processInstruction(const Between& instruction, const LocationsMap& locations)
{
  const auto [location, location1, location2] = instruction;
  const auto coordinates1 = locations.at(location1);
  const auto coordinates2 = locations.at(location2);
  return {
    .x = (coordinates1.x + coordinates2.x) / 2,
    .y = (coordinates1.y + coordinates2.y) / 2,
  };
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

using aoc::rational::Rational;

// Rational does not reduce on its own; keep every value in lowest terms so
// the int32 parts stay small (about 25 bits at most on the puzzle input).
Rational
reduced(Rational value)
{
  value.reduce();
  return value;
}

std::int64_t
toInteger(const Rational& value)
{
  if (!value.isInteger()) {
    throw std::runtime_error("location is not on whole coordinates");
  }
  return value.nom / value.denom;
}

// One linear equation: sum of coefficient * unknown == rhs.
struct Equation
{
  std::map<std::size_t, Rational> coefficients;
  Rational rhs;
};

// factor is taken by value: callers pass a coefficient of target itself,
// which this function overwrites.
void
addMultiple(Equation& target, const Equation& source, Rational factor)
{
  for (const auto& [column, coefficient] : source.coefficients) {
    auto& entry =
      target.coefficients.try_emplace(column, Rational{}).first->second;
    entry = reduced(entry - (factor * coefficient));
    if (entry.nom == 0) {
      target.coefficients.erase(column);
    }
  }
  target.rhs = reduced(target.rhs - (factor * source.rhs));
}

// Gauss-Jordan elimination on sparse equations. Returns the reduced
// equations keyed by their pivot unknown; an unknown is determined when its
// equation has no other terms left.
std::map<std::size_t, Equation>
eliminate(const std::vector<Equation>& equations)
{
  std::map<std::size_t, Equation> pivots{};
  for (auto equation : equations) {
    for (auto it = equation.coefficients.begin();
         it != equation.coefficients.end();) {
      const auto pivot = pivots.find(it->first);
      if (pivot == pivots.end()) {
        ++it;
        continue;
      }
      addMultiple(equation, pivot->second, it->second);
      it = equation.coefficients.begin();
    }
    if (equation.coefficients.empty()) {
      if (equation.rhs.nom != 0) {
        throw std::runtime_error("instructions contradict each other");
      }
      continue;
    }
    const auto [column, leading] = *equation.coefficients.begin();
    for (auto& [term, coefficient] : equation.coefficients) {
      coefficient = reduced(coefficient / leading);
    }
    equation.rhs = reduced(equation.rhs / leading);
    for (auto& [otherColumn, other] : pivots) {
      if (const auto term = other.coefficients.find(column);
          term != other.coefficients.end()) {
        addMultiple(other, equation, term->second);
      }
    }
    pivots.emplace(column, std::move(equation));
  }
  return pivots;
}

// Solves every instruction at once as a linear system, one axis at a time,
// so locations that no single instruction pins down can still be found.
Coordinates
locate(const Input& input, const std::string& target)
{
  std::unordered_map<std::string, std::size_t> indices{};
  const auto indexOf = [&indices](const std::string& name) {
    return indices.try_emplace(name, indices.size()).first->second;
  };

  std::array<std::vector<Equation>, 2> equations{};
  auto& [xEquations, yEquations] = equations;
  const auto addEquation =
    [&equations](
      std::initializer_list<std::pair<std::size_t, std::int64_t>> terms,
      std::array<std::int64_t, 2> rhs) {
      for (std::size_t axis = 0; axis < equations.size(); ++axis) {
        Equation equation{
          .coefficients = {},
          .rhs = Rational{ rhs.at(axis) },
        };
        for (const auto& [column, coefficient] : terms) {
          auto& entry =
            equation.coefficients.try_emplace(column, Rational{}).first->second;
          entry = reduced(entry + Rational{ coefficient });
          if (entry.nom == 0) {
            equation.coefficients.erase(column);
          }
        }
        equations.at(axis).push_back(std::move(equation));
      }
    };

  for (const auto& instruction : input) {
    std::visit(
      [&](const auto& i) {
        using T = std::decay_t<decltype(i)>;
        const auto location = indexOf(i.location);
        if constexpr (std::is_same_v<T, At>) {
          addEquation(
            { { location, 1 } },
            { static_cast<std::int64_t>(i.x), static_cast<std::int64_t>(i.y) });
        } else if constexpr (std::is_same_v<T, From>) {
          addEquation({ { location, 1 }, { indexOf(i.origin), -1 } },
                      { i.x, i.y });
        } else {
          addEquation(
            {
              { location, 2 },
              { indexOf(i.location1), -1 },
              { indexOf(i.location2), -1 },
            },
            { 0, 0 });
        }
      },
      instruction);
  }

  const auto found = indices.find(target);
  if (found == indices.end()) {
    return {}; // e.g. the part 1 example, which has no such location
  }
  const auto column = found->second;
  const auto solveAxis = [column](const std::vector<Equation>& axis) {
    const auto pivots = eliminate(axis);
    const auto it = pivots.find(column);
    if (it == pivots.end() || it->second.coefficients.size() != 1) {
      throw std::runtime_error("instructions do not determine the location");
    }
    return toInteger(it->second.rhs);
  };
  return { .x = solveAxis(xEquations), .y = solveAxis(yEquations) };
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
  return { shovelCoordinates, locate(input, "X") };
}

}
