#include <algorithm>
#include <span>
#include <string>

#include "absl/container/flat_hash_map.h"
#include "absl/log/absl_check.h"
#include "absl/status/statusor.h"
#include "absl/strings/numbers.h"
#include "cpp/registry.h"

namespace aoc2026 {
namespace {
constexpr std::string_view kCycle = "roygbv";

int GetDistanceToNextStop(char current, char next) {
  const auto from = kCycle.find(current);
  const auto to = kCycle.find(next);

  ABSL_CHECK_NE(from, std::string_view::npos);
  ABSL_CHECK_NE(to, std::string_view::npos);

  const int n = static_cast<int>(kCycle.size());
  const int d = (static_cast<int>(to) - static_cast<int>(from) + n) % n;
  return d == 0 ? n : d;
}

int ComputeDistanceForInstructions(std::string_view instructions) {
  int step_count = 0;
  char current = 'r';
  for (char next : instructions) {
    step_count += GetDistanceToNextStop(current, next);
    current = next;
  }

  return step_count;
}

std::string RearrangeInstructions(std::string_view original_instructions) {
  std::array<int, 6> counts = { 0, 0, 0, 0, 0, 0};
  for (char c : original_instructions)
    ++counts[kCycle.find(c)];

  std::string order;
  order.reserve(original_instructions.size());
  for (char c : std::string_view("rvbgyo")) { // the cycle backwards from 'r'
    order.append(counts[kCycle.find(c)], c);
  }
  return order;
}

absl::StatusOr<Answer> Solve(std::span<const std::string> lines) {
  if (lines.empty())
    return absl::InvalidArgumentError("");

  std::string_view instructions = lines[0];
  std::string rearranged_instructions = RearrangeInstructions(instructions);
  return Answer{.part_one = ComputeDistanceForInstructions(instructions),
                .part_two =
                    ComputeDistanceForInstructions(rearranged_instructions)};
}

const auto kDontCare = RegisterSolver(2, &Solve);
} // namespace
} // namespace aoc2026