#include "cpp/registry.h"

#include "absl/base/no_destructor.h"
#include "absl/container/flat_hash_map.h"
#include "absl/functional/function_ref.h"
#include "absl/status/status.h"

namespace aoc2026 {
namespace {
absl::flat_hash_map<int, SolverFn> &GetRegistry() {
  static absl::NoDestructor<absl::flat_hash_map<int, SolverFn>> reg;
  return *reg;
}
} // namespace

absl::Status RegisterSolver(int problem, SolverFn fn) {
  auto &registry = GetRegistry();
  auto [unused, inserted] = registry.try_emplace(problem, fn);
  if (!inserted) {
    return absl::FailedPreconditionError(
        absl::StrCat("Solver for problem ", problem, " already registered"));
  }

  return absl::OkStatus();
}

absl::StatusOr<SolverFn> GetSolver(int problem) {
  auto& registry = GetRegistry();
  if (auto it = registry.find(problem); it != registry.end()) {
    return it->second;
  }

  return absl::NotFoundError(absl::StrCat("Solver for problem ", problem, " not found."));
}

} // namespace aoc2026