#include "aoc24/day23.hpp"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace aoc24::day23 {

namespace {

// For every computer, the connected ones that come later in the alphabet. So
// every set of computers is found only once, in alphabetical order.
using Network = std::map<std::string, std::set<std::string>>;

Network
createNetwork(const Input& input)
{
  Network network{};
  for (const auto& [lhs, rhs] : input) {
    const auto& [first, second] = std::minmax(lhs, rhs);
    network[first].insert(second);
    network.try_emplace(second);
  }
  return network;
}

std::size_t
countTriples(const Network& network)
{
  std::size_t count = 0;
  for (const auto& [first, neighbours] : network) {
    for (const auto& second : neighbours) {
      for (const auto& third : network.at(second)) {
        const auto hasHistorian = first.starts_with('t') ||
                                  second.starts_with('t') ||
                                  third.starts_with('t');
        if (hasHistorian && neighbours.contains(third)) {
          ++count;
        }
      }
    }
  }
  return count;
}

struct Group
{
  std::vector<std::string> members;
  // The later computers that are connected to all members.
  std::vector<std::string> candidates;
};

// The names in the largest group in which all computers are connected.
std::vector<std::string>
findLargestGroup(const Network& network)
{
  std::vector<std::string> largest{};
  std::vector<Group> groups{};
  for (const auto& [name, neighbours] : network) {
    groups.push_back({
      .members = { name },
      .candidates = { neighbours.begin(), neighbours.end() },
    });
  }
  while (!groups.empty()) {
    const Group group = std::move(groups.back());
    groups.pop_back();
    const auto& [members, candidates] = group;
    if (members.size() > largest.size()) {
      largest = members;
    }
    if (members.size() + candidates.size() <= largest.size()) {
      continue;
    }
    for (const auto& candidate : candidates) {
      Group extended{ .members = members, .candidates = {} };
      extended.members.push_back(candidate);
      std::ranges::set_intersection(candidates,
                                    network.at(candidate),
                                    std::back_inserter(extended.candidates));
      groups.push_back(std::move(extended));
    }
  }
  return largest;
}

std::string
join(const std::vector<std::string>& names)
{
  std::string joined{};
  for (const auto& name : names) {
    if (!joined.empty()) {
      joined += ',';
    }
    joined += name;
  }
  return joined;
}

}

Result
solve(const Input& input)
{
  const auto network = createNetwork(input);
  return {
    .part1 = countTriples(network),
    .part2 = join(findLargestGroup(network)),
  };
}

}
