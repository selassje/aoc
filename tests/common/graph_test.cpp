#include <catch2/catch_test_macros.hpp>

import aoc.graph;
import std;

namespace {

// Counts how many times the weights are added to a distance.
struct CountingWeight
{
  std::uint64_t value{};
  std::size_t* additions{};

  friend std::uint64_t operator+(std::uint64_t distance,
                                 const CountingWeight& weight)
  {
    ++*weight.additions;
    return distance + weight.value;
  }
};

}

TEST_CASE("Graph shortest distance", "[Graph]")
{
  aoc::graph::Graph<char, std::uint64_t> graph{ std::string{ "SABT" } };
  graph['S', 'A'] = 1;
  graph['S', 'B'] = 4;
  graph['A', 'B'] = 2;
  graph['A', 'T'] = 4;
  graph['B', 'T'] = 1;

  REQUIRE(graph.findShortestDistance({ .src = 'S', .dst = 'S' }) == 0);
  REQUIRE(graph.findShortestDistance({ .src = 'S', .dst = 'T' }) == 4);
  REQUIRE(graph.findShortestDistance({ .src = 'T', .dst = 'S' }) ==
          std::numeric_limits<std::uint64_t>::max());
}

// The distance to C improves while C is still waiting in the queue. It must not
// be left there under its old distance and be visited again.
TEST_CASE("Graph shortest distance visits every vertex once", "[Graph]")
{
  std::size_t additions = 0;
  const auto weight = [&](std::uint64_t value) {
    return CountingWeight{ .value = value, .additions = &additions };
  };
  aoc::graph::Graph<char, CountingWeight> graph{ std::string{ "SABDCT" } };
  graph['S', 'A'] = weight(1);
  graph['S', 'B'] = weight(3);
  graph['S', 'D'] = weight(4);
  graph['S', 'C'] = weight(4);
  graph['A', 'C'] = weight(1);
  graph['C', 'T'] = weight(1);
  constexpr std::size_t edges = 6;

  REQUIRE(graph.findShortestDistance({ .src = 'S', .dst = 'T' }) == 3);
  REQUIRE(additions == edges);
}
