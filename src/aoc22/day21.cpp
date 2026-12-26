#include "aoc22/day21.hpp"

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>

namespace aoc22::day21 {

namespace {

constexpr std::string_view ROOT = "root";
constexpr std::string_view HUMAN = "humn";

std::int64_t
apply(Operator op, std::int64_t left, std::int64_t right)
{
  switch (op) {
    case Operator::Add:
      return left + right;
    case Operator::Subtract:
      return left - right;
    case Operator::Multiply:
      return left * right;
    case Operator::Divide:
      if (right == 0) {
        throw std::domain_error("Division by zero");
      }
      return left / right;
  }
  throw std::invalid_argument("Invalid operator");
}

std::int64_t
exactQuotient(std::int64_t dividend, std::int64_t divisor)
{
  if (divisor == 0 || dividend % divisor != 0) {
    throw std::domain_error("No integer to yell");
  }
  return dividend / divisor;
}

// The left operand for which "left op right" gives result.
std::int64_t
solveLeft(Operator op, std::int64_t result, std::int64_t right)
{
  switch (op) {
    case Operator::Add:
      return result - right;
    case Operator::Subtract:
      return result + right;
    case Operator::Multiply:
      return exactQuotient(result, right);
    case Operator::Divide:
      return result * right;
  }
  throw std::invalid_argument("Invalid operator");
}

// The right operand for which "left op right" gives result.
std::int64_t
solveRight(Operator op, std::int64_t left, std::int64_t result)
{
  switch (op) {
    case Operator::Add:
      return result - left;
    case Operator::Subtract:
      return left - result;
    case Operator::Multiply:
      return exactQuotient(result, left);
    case Operator::Divide:
      return exactQuotient(left, result);
  }
  throw std::invalid_argument("Invalid operator");
}

class Troop
{
public:
  explicit Troop(const Input& monkeys)
  {
    for (const Monkey& monkey : monkeys) {
      m_jobs.emplace(monkey.name, &monkey.job);
    }
  }

  // The number the monkey yells, memoised: monkeys can share inputs.
  std::int64_t yell(const std::string& name)
  {
    if (const auto known = m_yelled.find(name); known != m_yelled.end()) {
      return known->second;
    }
    const auto& job = *m_jobs.at(name);
    std::int64_t number = 0;
    if (const auto* const operation = std::get_if<Operation>(&job)) {
      number =
        apply(operation->op, yell(operation->left), yell(operation->right));
    } else {
      number = std::get<std::int64_t>(job);
    }
    m_yelled.emplace(name, number);
    return number;
  }

  // Whether the monkey's number depends on what you yell.
  bool hears(const std::string& name)
  {
    if (name == HUMAN) {
      return true;
    }
    const auto* const operation = std::get_if<Operation>(m_jobs.at(name));
    return operation != nullptr &&
           (hears(operation->left) || hears(operation->right));
  }

  // The number you must yell for root's two monkeys to match. Every monkey
  // is heard by at most one other, so a single path leads from root to you:
  // walk it, undoing each operation on the side that hears you.
  std::int64_t humanNumber()
  {
    const auto& equality = std::get<Operation>(*m_jobs.at(std::string{ ROOT }));
    const bool leftHears = hears(equality.left);
    std::string current = leftHears ? equality.left : equality.right;
    std::int64_t target = yell(leftHears ? equality.right : equality.left);
    while (current != HUMAN) {
      const auto& operation = std::get<Operation>(*m_jobs.at(current));
      if (hears(operation.left)) {
        target = solveLeft(operation.op, target, yell(operation.right));
        current = operation.left;
      } else {
        target = solveRight(operation.op, yell(operation.left), target);
        current = operation.right;
      }
    }
    return target;
  }

private:
  std::unordered_map<std::string, const std::variant<std::int64_t, Operation>*>
    m_jobs;
  std::unordered_map<std::string, std::int64_t> m_yelled;
};

}

Result
solve(const Input& input)
{
  Troop troop{ input };
  return {
    .part1 = troop.yell(std::string{ ROOT }),
    .part2 = troop.humanNumber(),
  };
}

}
