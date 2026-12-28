#include "aoc23/day25.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

namespace aoc23::day25 {

namespace {

// One direction of a wire, which can carry a single unit of flow.
struct Arc
{
  std::size_t source;
  std::size_t target;
  std::size_t capacity;
};

struct Network
{
  // The two directions of a wire are next to each other.
  std::vector<Arc> arcs;
  // The indices of the arcs that leave every component.
  std::vector<std::vector<std::size_t>> outgoing;
};

Network
connect(const Input& input)
{
  Network network{};
  std::map<std::string, std::size_t> indices{};
  const auto findIndex = [&](const std::string& name) {
    const auto [it, isNew] = indices.try_emplace(name, indices.size());
    if (isNew) {
      network.outgoing.emplace_back();
    }
    return it->second;
  };
  const auto addArc = [&](const Arc& arc) {
    network.outgoing.at(arc.source).push_back(network.arcs.size());
    network.arcs.push_back(arc);
  };
  for (const auto& [name, others] : input) {
    const auto component = findIndex(name);
    for (const auto& otherName : others) {
      const auto other = findIndex(otherName);
      addArc({ .source = component, .target = other, .capacity = 1 });
      addArc({ .source = other, .target = component, .capacity = 1 });
    }
  }
  return network;
}

// The arc through which every component is reached from the first one, using
// only arcs with some capacity left.
using Reached = std::vector<std::optional<std::size_t>>;

Reached
findReached(const Network& network)
{
  Reached reached(network.outgoing.size());
  std::queue<std::size_t> queue{};
  queue.push(0);
  while (!queue.empty()) {
    const auto component = queue.front();
    queue.pop();
    for (const auto index : network.outgoing.at(component)) {
      const auto& arc = network.arcs.at(index);
      if (arc.capacity > 0 && arc.target != 0 && !reached.at(arc.target)) {
        reached.at(arc.target) = index;
        queue.push(arc.target);
      }
    }
  }
  return reached;
}

// The size of the first component's group if cutting three wires separates it
// from the target. There are as many separate paths between two components as
// wires that have to be cut, so then the target is out of reach once three
// paths are used up.
std::optional<std::size_t>
findGroupSize(Network network, std::size_t target)
{
  constexpr std::size_t cuts = 3;
  for (std::size_t paths = 0; paths <= cuts; ++paths) {
    const auto reached = findReached(network);
    if (!reached.at(target)) {
      const auto others = std::ranges::count_if(
        reached, [](const auto& arc) { return arc.has_value(); });
      return static_cast<std::size_t>(others) + 1;
    }
    // Only the first component has no arc that leads to it.
    for (auto index = reached.at(target); index;
         index = reached.at(network.arcs.at(*index).source)) {
      const auto opposite = *index % 2 == 0 ? *index + 1 : *index - 1;
      --network.arcs.at(*index).capacity;
      ++network.arcs.at(opposite).capacity;
    }
  }
  return std::nullopt;
}

}

Result
solve(const Input& input)
{
  const auto network = connect(input);
  const auto components = network.outgoing.size();
  for (std::size_t target = 1; target < components; ++target) {
    const auto size = findGroupSize(network, target);
    if (size) {
      return { .part1 = *size * (components - *size) };
    }
  }
  throw std::invalid_argument("Three cuts cannot divide the components");
}

}
