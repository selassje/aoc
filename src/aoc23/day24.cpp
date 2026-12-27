#include "aoc23/day24.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace aoc23::day24 {

namespace {

struct HailstonePair
{
  Hailstone a;
  Hailstone b;
};

bool
isCrossing(const HailstonePair& pair, const TestArea& area)
{
  const auto& [a, b] = pair;
  const auto cross = [](const Vector& lhs, const Vector& rhs) {
    return (lhs.x * rhs.y) - (lhs.y * rhs.x);
  };
  const auto determinant = cross(a.velocity, b.velocity);
  if (determinant == 0) {
    return false;
  }

  // The times at which the hailstones reach the crossing, multiplied by the
  // determinant. The coordinates have up to 15 digits and the velocities 3, so
  // this fits into 64 bits.
  const Vector distance{
    .x = b.position.x - a.position.x,
    .y = b.position.y - a.position.y,
    .z = 0,
  };
  const auto timeA = cross(distance, b.velocity);
  const auto timeB = cross(distance, a.velocity);
  const auto isPast = [&](std::int64_t time) {
    return time != 0 && (time < 0) != (determinant < 0);
  };
  if (isPast(timeA) || isPast(timeB)) {
    return false;
  }

  const auto time =
    static_cast<double>(timeA) / static_cast<double>(determinant);
  const auto isInside = [&](std::int64_t position, std::int64_t velocity) {
    const auto coordinate =
      static_cast<double>(position) + (static_cast<double>(velocity) * time);
    return coordinate >= area.min && coordinate <= area.max;
  };
  return isInside(a.position.x, a.velocity.x) &&
         isInside(a.position.y, a.velocity.y);
}

// An integer modulo a prime that is small enough to multiply in 64 bits.
template<std::int64_t PRIME>
struct Modular
{
  std::int64_t value{};

  Modular() = default;
  explicit Modular(std::int64_t number)
    : value(((number % PRIME) + PRIME) % PRIME)
  {
  }

  bool operator==(const Modular&) const = default;

  friend Modular operator+(const Modular& lhs, const Modular& rhs)
  {
    return Modular{ lhs.value + rhs.value };
  }
  friend Modular operator-(const Modular& lhs, const Modular& rhs)
  {
    return Modular{ lhs.value - rhs.value };
  }
  friend Modular operator*(const Modular& lhs, const Modular& rhs)
  {
    return Modular{ lhs.value * rhs.value };
  }

  // By Fermat's little theorem.
  [[nodiscard]] Modular inverse() const
  {
    Modular result{ 1 };
    Modular power = *this;
    for (auto exponent = PRIME - 2; exponent > 0; exponent /= 2) {
      if (exponent % 2 == 1) {
        result = result * power;
      }
      power = power * power;
    }
    return result;
  }
};

constexpr std::size_t UNKNOWNS = 6;

// The factors of the rock's position and velocity, followed by the constant.
template<typename Number>
using Equation = std::array<Number, UNKNOWNS + 1>;

// The rock at P with the velocity V hits a hailstone at p with the velocity v
// if (P - p) x (V - v) = 0. The only part that is not linear is P x V. It is
// the same for all hailstones, so it cancels out between any two of them.
template<typename Number>
std::vector<Equation<Number>>
findEquations(const Input& input)
{
  using Numbers = std::array<Number, 3>;
  const auto convert = [](const Vector& vector) {
    return Numbers{
      Number{ vector.x },
      Number{ vector.y },
      Number{ vector.z },
    };
  };
  const auto& first = input.front();
  const auto firstPosition = convert(first.position);
  const auto firstVelocity = convert(first.velocity);

  std::vector<Equation<Number>> equations{};
  for (const auto& hailstone : input) {
    const auto position = convert(hailstone.position);
    const auto velocity = convert(hailstone.velocity);
    for (std::size_t axis = 0; axis < 3; ++axis) {
      // The component of the cross products along this axis.
      const auto i = (axis + 1) % 3;
      const auto j = (axis + 2) % 3;
      Equation<Number> equation{};
      equation.at(i) = velocity.at(j) - firstVelocity.at(j);
      equation.at(j) = firstVelocity.at(i) - velocity.at(i);
      equation.at(3 + i) = firstPosition.at(j) - position.at(j);
      equation.at(3 + j) = position.at(i) - firstPosition.at(i);
      equation.at(UNKNOWNS) = (position.at(i) * velocity.at(j)) -
                              (position.at(j) * velocity.at(i)) -
                              (firstPosition.at(i) * firstVelocity.at(j)) +
                              (firstPosition.at(j) * firstVelocity.at(i));
      equations.push_back(equation);
    }
  }
  return equations;
}

// The sum of the coordinates of the rock's position, by Gaussian elimination.
template<typename Number>
Number
findPositionSum(const Input& input)
{
  auto equations = findEquations<Number>(input);
  if (equations.size() < UNKNOWNS) {
    throw std::invalid_argument("Not enough hailstones");
  }
  for (std::size_t column = 0; column < UNKNOWNS; ++column) {
    auto pivot = column;
    while (pivot < equations.size() &&
           equations.at(pivot).at(column) == Number{}) {
      ++pivot;
    }
    if (pivot == equations.size()) {
      throw std::invalid_argument("The rock's throw is ambiguous");
    }
    std::swap(equations.at(column), equations.at(pivot));

    auto& pivotRow = equations.at(column);
    const auto inverse = pivotRow.at(column).inverse();
    for (auto& factor : pivotRow) {
      factor = factor * inverse;
    }
    for (std::size_t row = 0; row < equations.size(); ++row) {
      const Number factor = equations.at(row).at(column);
      if (row == column || factor == Number{}) {
        continue;
      }
      for (std::size_t i = column; i <= UNKNOWNS; ++i) {
        equations.at(row).at(i) =
          equations.at(row).at(i) - (factor * pivotRow.at(i));
      }
    }
  }
  // The other hailstones have to agree with the solution.
  for (std::size_t row = UNKNOWNS; row < equations.size(); ++row) {
    if (equations.at(row).at(UNKNOWNS) != Number{}) {
      throw std::invalid_argument("No rock can hit all hailstones");
    }
  }
  return equations.at(0).at(UNKNOWNS) + equations.at(1).at(UNKNOWNS) +
         equations.at(2).at(UNKNOWNS);
}

// The exact calculation does not fit into 64 bits, but the result does. So it
// is calculated modulo two primes and combined with the Chinese remainder
// theorem.
std::int64_t
findRock(const Input& input)
{
  constexpr std::int64_t prime1 = 2147483647;
  constexpr std::int64_t prime2 = 2147483629;
  using Number2 = Modular<prime2>;
  const auto sum1 = findPositionSum<Modular<prime1>>(input).value;
  const auto sum2 = findPositionSum<Number2>(input);
  const auto multiple = (sum2 - Number2{ sum1 }) * Number2{ prime1 }.inverse();
  const auto sum = sum1 + (prime1 * multiple.value);
  constexpr auto product = prime1 * prime2;
  return sum > product / 2 ? sum - product : sum;
}

}

std::size_t
countCrossings(const Input& input, const TestArea& area)
{
  std::size_t crossings = 0;
  for (std::size_t i = 0; i < input.size(); ++i) {
    for (std::size_t j = i + 1; j < input.size(); ++j) {
      if (isCrossing({ .a = input.at(i), .b = input.at(j) }, area)) {
        ++crossings;
      }
    }
  }
  return crossings;
}

Result
solve(const Input& input)
{
  constexpr TestArea area{ .min = 200000000000000, .max = 400000000000000 };
  return { .part1 = countCrossings(input, area), .part2 = findRock(input) };
}

}
