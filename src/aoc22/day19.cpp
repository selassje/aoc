#include "aoc22/day19.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <ranges>

namespace aoc22::day19 {

namespace {

constexpr std::uint32_t MINUTES = 24;
constexpr std::uint32_t EXTENDED_MINUTES = 32;
constexpr std::size_t INTACT_BLUEPRINTS = 3;

struct Resources
{
  std::uint32_t ore;
  std::uint32_t clay;
  std::uint32_t obsidian;
};

struct State
{
  std::uint32_t minutesLeft;
  Resources robots;
  Resources stock;
  // Geodes that the geode robots built so far will have opened by the end.
  std::uint32_t geodes;
};

// Minutes to wait until stock covers cost at the given rate, if ever.
std::optional<std::uint32_t>
waitFor(std::uint32_t cost, std::uint32_t stock, std::uint32_t rate)
{
  if (stock >= cost) {
    return 0;
  }
  if (rate == 0) {
    return std::nullopt;
  }
  return (cost - stock + rate - 1) / rate;
}

std::optional<std::uint32_t>
waitFor(const Resources& cost, const State& state)
{
  const auto ore = waitFor(cost.ore, state.stock.ore, state.robots.ore);
  const auto clay = waitFor(cost.clay, state.stock.clay, state.robots.clay);
  const auto obsidian =
    waitFor(cost.obsidian, state.stock.obsidian, state.robots.obsidian);
  if (!ore || !clay || !obsidian) {
    return std::nullopt;
  }
  return std::max({ *ore, *clay, *obsidian });
}

// Searches over which robot to build next, skipping ahead to the minute it
// becomes affordable; waiting without a plan is never better.
class Search
{
public:
  explicit Search(const Blueprint& blueprint)
    : m_oreRobot{ .ore = blueprint.oreRobotOre, .clay = 0, .obsidian = 0 }
    , m_clayRobot{ .ore = blueprint.clayRobotOre, .clay = 0, .obsidian = 0 }
    , m_obsidianRobot{ .ore = blueprint.obsidianRobotOre,
                       .clay = blueprint.obsidianRobotClay,
                       .obsidian = 0, }
    , m_geodeRobot{ .ore = blueprint.geodeRobotOre,
                    .clay = 0,
                    .obsidian = blueprint.geodeRobotObsidian, }
    // The factory builds one robot a minute, so collecting more of a
    // resource per minute than any robot costs is useless.
    , m_maxRobots{ .ore = std::max({ blueprint.oreRobotOre,
                                     blueprint.clayRobotOre,
                                     blueprint.obsidianRobotOre,
                                     blueprint.geodeRobotOre, }),
                   .clay = blueprint.obsidianRobotClay,
                   .obsidian = blueprint.geodeRobotObsidian, }
  {
  }

  std::uint32_t maxGeodes(std::uint32_t minutes)
  {
    m_best = 0;
    explore({
      .minutesLeft = minutes,
      .robots = { .ore = 1, .clay = 0, .obsidian = 0 },
      .stock = { .ore = 0, .clay = 0, .obsidian = 0 },
      .geodes = 0,
    });
    return m_best;
  }

private:
  enum class Robot : std::uint8_t
  {
    Ore,
    Clay,
    Obsidian,
    Geode,
  };

  void explore(const State& state)
  {
    m_best = std::max(m_best, state.geodes);
    // Even a new geode robot every remaining minute cannot beat the best.
    const std::uint32_t left = state.minutesLeft;
    if (left == 0 || state.geodes + ((left * (left - 1)) / 2) <= m_best) {
      return;
    }
    build(state, Robot::Geode, m_geodeRobot);
    if (state.robots.obsidian < m_maxRobots.obsidian) {
      build(state, Robot::Obsidian, m_obsidianRobot);
    }
    if (state.robots.clay < m_maxRobots.clay) {
      build(state, Robot::Clay, m_clayRobot);
    }
    if (state.robots.ore < m_maxRobots.ore) {
      build(state, Robot::Ore, m_oreRobot);
    }
  }

  void build(const State& state, Robot robot, const Resources& cost)
  {
    const auto wait = waitFor(cost, state);
    // A robot finished in the last minute collects nothing.
    if (!wait || *wait + 1 >= state.minutesLeft) {
      return;
    }
    const std::uint32_t elapsed = *wait + 1;
    State next{
      .minutesLeft = state.minutesLeft - elapsed,
      .robots = state.robots,
      .stock = {
        .ore = state.stock.ore + (state.robots.ore * elapsed) - cost.ore,
        .clay = state.stock.clay + (state.robots.clay * elapsed) - cost.clay,
        .obsidian = state.stock.obsidian +
                    (state.robots.obsidian * elapsed) - cost.obsidian,
      },
      .geodes = state.geodes,
    };
    switch (robot) {
      case Robot::Ore:
        ++next.robots.ore;
        break;
      case Robot::Clay:
        ++next.robots.clay;
        break;
      case Robot::Obsidian:
        ++next.robots.obsidian;
        break;
      case Robot::Geode:
        next.geodes += next.minutesLeft;
        break;
    }
    explore(next);
  }

  Resources m_oreRobot;
  Resources m_clayRobot;
  Resources m_obsidianRobot;
  Resources m_geodeRobot;
  Resources m_maxRobots;
  std::uint32_t m_best = 0;
};

}

Result
solve(const Input& input)
{
  std::size_t qualityLevels = 0;
  for (const Blueprint& blueprint : input) {
    qualityLevels +=
      std::size_t{ blueprint.id } * Search{ blueprint }.maxGeodes(MINUTES);
  }
  std::size_t geodesProduct = 1;
  for (const Blueprint& blueprint :
       input | std::views::take(INTACT_BLUEPRINTS)) {
    geodesProduct *= Search{ blueprint }.maxGeodes(EXTENDED_MINUTES);
  }
  return { .part1 = qualityLevels, .part2 = geodesProduct };
}

}
