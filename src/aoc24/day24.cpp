#include "aoc24/day24.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <format>
#include <map>
#include <ranges>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace aoc24::day24 {

namespace {

bool
calculate(Operation operation, const std::pair<bool, bool>& inputs)
{
  const auto [lhs, rhs] = inputs;
  switch (operation) {
    case Operation::AND:
      return lhs && rhs;
    case Operation::OR:
      return lhs || rhs;
    case Operation::XOR:
      return lhs != rhs;
  }
  throw std::invalid_argument("Unknown operation");
}

// The values of all wires, once every gate has its output.
Wires
simulate(const Input& input)
{
  auto wires = input.wires;
  auto waiting = input.gates;
  while (!waiting.empty()) {
    const auto finished = std::erase_if(waiting, [&](const Gate& gate) {
      const auto lhs = wires.find(gate.lhs);
      const auto rhs = wires.find(gate.rhs);
      if (lhs == wires.end() || rhs == wires.end()) {
        return false;
      }
      wires[gate.output] =
        calculate(gate.operation, { lhs->second, rhs->second });
      return true;
    });
    if (finished == 0) {
      throw std::invalid_argument("Some gates never get their inputs");
    }
  }
  return wires;
}

using WirePair = std::pair<std::string, std::string>;

WirePair
sortWires(const WirePair& wires)
{
  return std::minmax(wires.first, wires.second);
}

// The gates, found by what they calculate.
class Circuit
{
public:
  explicit Circuit(const std::vector<Gate>& gates)
  {
    for (const auto& [lhs, operation, rhs, output] : gates) {
      m_Outputs[{ operation, sortWires({ lhs, rhs }) }] = output;
    }
  }

  // The output of the gate with the two inputs. If there is no such gate, one
  // of them is wrong and is swapped with the one that the gate expects.
  std::string connect(Operation operation, WirePair& inputs)
  {
    const auto exact = m_Outputs.find({ operation, sortWires(inputs) });
    if (exact != m_Outputs.end()) {
      return exact->second;
    }
    auto& [lhs, rhs] = inputs;
    for (const auto& [key, output] : m_Outputs) {
      const auto& [first, second] = key.second;
      const auto isLhs = first == lhs || second == lhs;
      const auto isRhs = first == rhs || second == rhs;
      if (key.first != operation || (!isLhs && !isRhs)) {
        continue;
      }
      auto& wrong = isLhs ? rhs : lhs;
      const auto& known = isLhs ? lhs : rhs;
      const std::string expected = first == known ? second : first;
      swapOutputs({ wrong, expected });
      wrong = expected;
      return output;
    }
    throw std::invalid_argument("The gates are not an adder");
  }

  void swapOutputs(const WirePair& wires)
  {
    const auto& [first, second] = wires;
    for (auto& output : m_Outputs | std::views::values) {
      if (output == first) {
        output = second;
      } else if (output == second) {
        output = first;
      }
    }
    m_Swapped.insert(first);
    m_Swapped.insert(second);
  }

  [[nodiscard]] const std::set<std::string>& swapped() const
  {
    return m_Swapped;
  }

private:
  std::map<std::pair<Operation, WirePair>, std::string> m_Outputs;
  std::set<std::string> m_Swapped;
};

std::string
nameWire(char prefix, std::size_t bit)
{
  return std::format("{}{:02}", prefix, bit);
}

}

// The wires with the lowest numbers are the least significant bits.
std::uint64_t
findOutput(const Input& input)
{
  const auto wires = simulate(input);
  std::uint64_t output = 0;
  for (const auto& [name, value] : wires | std::views::reverse) {
    if (name.starts_with('z')) {
      output = (output * 2) + (value ? 1 : 0);
    }
  }
  return output;
}

// The gates are a chain of adders, which calculate for every bit:
//   half = x XOR y
//   z = half XOR carry
//   next carry = (x AND y) OR (half AND carry)
// The bits are repaired in turn, starting with the lowest one.
std::string
findSwappedWires(const Input& input)
{
  constexpr std::size_t swappedWires = 8;
  Circuit circuit{ input.gates };
  const auto bits = input.wires.size() / 2;

  WirePair inputs{ nameWire('x', 0), nameWire('y', 0) };
  auto carry = circuit.connect(Operation::AND, inputs);
  for (std::size_t bit = 1; bit < bits; ++bit) {
    inputs = { nameWire('x', bit), nameWire('y', bit) };
    WirePair halfAndCarry{ circuit.connect(Operation::XOR, inputs), carry };
    const auto sum = circuit.connect(Operation::XOR, halfAndCarry);
    if (sum != nameWire('z', bit)) {
      circuit.swapOutputs({ sum, nameWire('z', bit) });
    }
    WirePair carries{ circuit.connect(Operation::AND, inputs),
                      circuit.connect(Operation::AND, halfAndCarry) };
    carry = circuit.connect(Operation::OR, carries);
  }

  const auto& swapped = circuit.swapped();
  if (carry != nameWire('z', bits) || swapped.size() != swappedWires) {
    throw std::invalid_argument("The adder cannot be repaired");
  }
  std::string joined{};
  for (const auto& wire : swapped) {
    if (!joined.empty()) {
      joined += ',';
    }
    joined += wire;
  }
  return joined;
}

Result
solve(const Input& input)
{
  return { .part1 = findOutput(input), .part2 = findSwappedWires(input) };
}

}
