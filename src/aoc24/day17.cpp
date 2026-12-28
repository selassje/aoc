#include "aoc24/day17.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace aoc24::day17 {

namespace {

constexpr std::uint64_t BASE = 8;

enum class Opcode : std::uint8_t
{
  ADV,
  BXL,
  BST,
  JNZ,
  BXC,
  OUT,
  BDV,
  CDV,
};

enum class Combo : std::uint8_t
{
  A = 4,
  B,
  C,
  RESERVED,
};

std::uint64_t
findCombo(const Registers& registers, std::uint64_t operand)
{
  switch (static_cast<Combo>(operand)) {
    case Combo::A:
      return registers.a;
    case Combo::B:
      return registers.b;
    case Combo::C:
      return registers.c;
    case Combo::RESERVED:
      throw std::invalid_argument("Reserved combo operand");
  }
  return operand;
}

std::string
join(const Numbers& numbers)
{
  std::string joined{};
  for (const auto number : numbers) {
    if (!joined.empty()) {
      joined += ',';
    }
    joined += std::to_string(number);
  }
  return joined;
}

}

Numbers
run(const Numbers& program, Registers& registers)
{
  auto& [a, b, c] = registers;
  const auto divide = [&](const std::uint64_t exponent) {
    // Shifting by all the bits or more is undefined.
    constexpr auto bits = std::numeric_limits<std::uint64_t>::digits;
    return exponent < bits ? a >> exponent : 0;
  };

  Numbers output{};
  std::size_t pointer = 0;
  while (pointer + 1 < program.size()) {
    const auto opcode = static_cast<Opcode>(program.at(pointer));
    const auto operand = program.at(pointer + 1);
    pointer += 2;
    switch (opcode) {
      case Opcode::ADV:
        a = divide(findCombo(registers, operand));
        break;
      case Opcode::BXL:
        b ^= operand;
        break;
      case Opcode::BST:
        b = findCombo(registers, operand) % BASE;
        break;
      case Opcode::JNZ:
        if (a != 0) {
          pointer = operand;
        }
        break;
      case Opcode::BXC:
        b ^= c;
        break;
      case Opcode::OUT:
        output.push_back(findCombo(registers, operand) % BASE);
        break;
      case Opcode::BDV:
        b = divide(findCombo(registers, operand));
        break;
      case Opcode::CDV:
        c = divide(findCombo(registers, operand));
        break;
    }
  }
  return output;
}

namespace {

// The program is a loop that removes the lowest three bits of A in every round.
// So the last outputs depend only on the highest bits, and A can be built from
// there, three bits at a time. This also relies on B and C not being carried
// over from one round to the next.
std::optional<std::uint64_t>
findCopyingValue(const Input& input)
{
  const auto& [initial, program] = input;
  std::vector<std::uint64_t> candidates{ 0 };
  for (std::size_t length = 1; length <= program.size(); ++length) {
    const auto expected = program | std::views::drop(program.size() - length);
    // The candidates stay in ascending order.
    std::vector<std::uint64_t> extended{};
    for (const auto candidate : candidates) {
      for (std::uint64_t bits = 0; bits < BASE; ++bits) {
        const auto value = (candidate * BASE) + bits;
        Registers registers{ .a = value, .b = initial.b, .c = initial.c };
        if (value > 0 &&
            std::ranges::equal(run(program, registers), expected)) {
          extended.push_back(value);
        }
      }
    }
    candidates = std::move(extended);
  }
  if (candidates.empty()) {
    return std::nullopt;
  }
  return candidates.front();
}

}

Result
solve(const Input& input)
{
  Registers registers = input.registers;
  return {
    .part1 = join(run(input.program, registers)),
    .part2 = findCopyingValue(input),
  };
}

}
