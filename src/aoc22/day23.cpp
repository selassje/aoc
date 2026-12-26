#include "aoc22/day23.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace aoc22::day23 {

namespace {

constexpr std::size_t CHECKED_ROUNDS = 10;

struct Offset
{
  std::int32_t row;
  std::int32_t col;
};

struct Direction
{
  Offset step;
  // The step and the two diagonals beside it must be free.
  std::array<Offset, 3> looks;
};

// Considered in this order in the first round, rotating by one each round.
constexpr std::array<Direction, 4> DIRECTIONS{
  Direction{ .step = { .row = -1, .col = 0 },
             .looks = { Offset{ .row = -1, .col = -1 },
                        Offset{ .row = -1, .col = 0 },
                        Offset{ .row = -1, .col = 1 }, }, },
  Direction{ .step = { .row = 1, .col = 0 },
             .looks = { Offset{ .row = 1, .col = -1 },
                        Offset{ .row = 1, .col = 0 },
                        Offset{ .row = 1, .col = 1 }, }, },
  Direction{ .step = { .row = 0, .col = -1 },
             .looks = { Offset{ .row = -1, .col = -1 },
                        Offset{ .row = 0, .col = -1 },
                        Offset{ .row = 1, .col = -1 }, }, },
  Direction{ .step = { .row = 0, .col = 1 },
             .looks = { Offset{ .row = -1, .col = 1 },
                        Offset{ .row = 0, .col = 1 },
                        Offset{ .row = 1, .col = 1 }, }, },
};

constexpr std::array<Offset, 8> NEIGHBOURS{
  Offset{ .row = -1, .col = -1 }, Offset{ .row = -1, .col = 0 },
  Offset{ .row = -1, .col = 1 },  Offset{ .row = 0, .col = -1 },
  Offset{ .row = 0, .col = 1 },   Offset{ .row = 1, .col = -1 },
  Offset{ .row = 1, .col = 0 },   Offset{ .row = 1, .col = 1 },
};

using Key = std::uint64_t;

Key
keyOf(const Elf& elf)
{
  constexpr unsigned shift = 32;
  return (Key{ static_cast<std::uint32_t>(elf.row) } << shift) |
         static_cast<std::uint32_t>(elf.col);
}

Elf
moved(const Elf& elf, const Offset& offset)
{
  return { .row = elf.row + offset.row, .col = elf.col + offset.col };
}

class Grove
{
public:
  explicit Grove(Input elves)
    : m_elves{ std::move(elves) }
  {
    for (const Elf& elf : m_elves) {
      m_occupied.insert(keyOf(elf));
    }
  }

  // Plays one round; returns whether any Elf moved.
  bool round()
  {
    std::vector<std::optional<Elf>> proposals(m_elves.size());
    std::unordered_map<Key, std::size_t> proposers{};
    for (std::size_t index = 0; index < m_elves.size(); ++index) {
      const auto proposal = propose(m_elves.at(index));
      if (proposal) {
        ++proposers[keyOf(*proposal)];
      }
      proposals.at(index) = proposal;
    }

    bool anyMoved = false;
    for (std::size_t index = 0; index < m_elves.size(); ++index) {
      const auto& proposal = proposals.at(index);
      if (proposal && proposers.at(keyOf(*proposal)) == 1) {
        m_occupied.erase(keyOf(m_elves.at(index)));
        m_occupied.insert(keyOf(*proposal));
        m_elves.at(index) = *proposal;
        anyMoved = true;
      }
    }
    m_first = (m_first + 1) % DIRECTIONS.size();
    return anyMoved;
  }

  // Empty tiles in the smallest rectangle containing every Elf.
  [[nodiscard]] std::size_t emptyGround() const
  {
    const auto [top, bottom] = std::ranges::minmax(m_elves, {}, &Elf::row);
    const auto [left, right] = std::ranges::minmax(m_elves, {}, &Elf::col);
    const auto height = static_cast<std::size_t>(bottom.row - top.row) + 1;
    const auto width = static_cast<std::size_t>(right.col - left.col) + 1;
    return (height * width) - m_elves.size();
  }

private:
  [[nodiscard]] bool isOccupied(const Elf& elf, const Offset& offset) const
  {
    return m_occupied.contains(keyOf(moved(elf, offset)));
  }

  [[nodiscard]] std::optional<Elf> propose(const Elf& elf) const
  {
    if (std::ranges::none_of(NEIGHBOURS, [&](const Offset& offset) {
          return isOccupied(elf, offset);
        })) {
      return std::nullopt;
    }
    for (std::size_t turn = 0; turn < DIRECTIONS.size(); ++turn) {
      const Direction& direction =
        DIRECTIONS.at((m_first + turn) % DIRECTIONS.size());
      if (std::ranges::none_of(direction.looks, [&](const Offset& offset) {
            return isOccupied(elf, offset);
          })) {
        return moved(elf, direction.step);
      }
    }
    return std::nullopt;
  }

  std::vector<Elf> m_elves;
  std::unordered_set<Key> m_occupied;
  std::size_t m_first = 0;
};

}

Result
solve(const Input& input)
{
  if (input.empty()) {
    return {};
  }
  Grove grove{ input };
  std::size_t emptyGround = 0;
  std::optional<std::size_t> settled{};
  for (std::size_t round = 1; !settled || round <= CHECKED_ROUNDS; ++round) {
    if (!grove.round() && !settled) {
      settled = round;
    }
    if (round == CHECKED_ROUNDS) {
      emptyGround = grove.emptyGround();
    }
  }
  return { .part1 = emptyGround, .part2 = *settled };
}

}
