#include "aoc23/day20.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc23::day20 {

namespace {

struct Pulse
{
  std::string source;
  std::string target;
  bool isHigh;
};

struct ModuleState
{
  ModuleType type{};
  std::vector<std::string> destinations;
  // Only used by flip-flops.
  bool isOn{};
  // Only used by conjunctions: whether the last pulse of every input was high.
  std::map<std::string, bool> memory;
};

using Modules = std::map<std::string, ModuleState>;

Modules
connect(const Input& input)
{
  Modules modules{};
  for (const auto& module : input) {
    auto& state = modules[module.name];
    state.type = module.type;
    state.destinations = module.destinations;
  }
  for (const auto& module : input) {
    for (const auto& destination : module.destinations) {
      const auto it = modules.find(destination);
      if (it != modules.end()) {
        it->second.memory[module.name] = false;
      }
    }
  }
  return modules;
}

// Updates the module and returns the kind of pulse that it sends, if any.
std::optional<bool>
receive(ModuleState& module, const Pulse& pulse)
{
  switch (module.type) {
    case ModuleType::Broadcaster:
      return pulse.isHigh;
    case ModuleType::FlipFlop:
      if (pulse.isHigh) {
        return std::nullopt;
      }
      module.isOn = !module.isOn;
      return module.isOn;
    case ModuleType::Conjunction:
      module.memory[pulse.source] = pulse.isHigh;
      return !std::ranges::all_of(
        module.memory, [](const auto& input) { return input.second; });
  }
  return std::nullopt;
}

template<typename OnPulse>
void
pushButton(Modules& modules, OnPulse onPulse)
{
  std::queue<Pulse> pulses{};
  pulses.push({ .source = "button", .target = "broadcaster", .isHigh = false });
  while (!pulses.empty()) {
    const Pulse pulse = std::move(pulses.front());
    pulses.pop();
    onPulse(pulse);

    const auto module = modules.find(pulse.target);
    if (module == modules.end()) {
      continue;
    }
    const auto isHigh = receive(module->second, pulse);
    if (!isHigh) {
      continue;
    }
    for (const auto& destination : module->second.destinations) {
      pulses.push({
        .source = pulse.target,
        .target = destination,
        .isHigh = *isHigh,
      });
    }
  }
}

std::size_t
warmUp(const Input& input)
{
  constexpr std::size_t pushes = 1000;
  auto modules = connect(input);
  std::size_t low = 0;
  std::size_t high = 0;
  for (std::size_t i = 0; i < pushes; ++i) {
    pushButton(modules,
               [&](const Pulse& pulse) { ++(pulse.isHigh ? high : low); });
  }
  return low * high;
}

// The machine is fed by a single conjunction. Each of its inputs sends a high
// pulse once per period, on the last button push of the period, so all of them
// do for the first time after the least common multiple of the periods. Returns
// 0 if there is no machine.
std::size_t
findPushesToTurnOn(const Input& input)
{
  const auto feeder = std::ranges::find_if(input, [](const Module& module) {
    return std::ranges::contains(module.destinations, std::string_view{ "rx" });
  });
  if (feeder == input.end()) {
    return 0;
  }

  auto modules = connect(input);
  const auto inputCount = modules.at(feeder->name).memory.size();
  std::map<std::string, std::size_t> periods{};
  for (std::size_t push = 1; periods.size() < inputCount; ++push) {
    pushButton(modules, [&](const Pulse& pulse) {
      if (pulse.isHigh && pulse.target == feeder->name) {
        periods.try_emplace(pulse.source, push);
      }
    });
  }
  return std::ranges::fold_left(
    periods, std::size_t{ 1 }, [](std::size_t pushes, const auto& period) {
      return std::lcm(pushes, period.second);
    });
}

}

Result
solve(const Input& input)
{
  return { .part1 = warmUp(input), .part2 = findPushesToTurnOn(input) };
}

}
