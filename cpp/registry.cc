#include "cpp/registry.h"

#include <span>
#include <string>

#include "absl/base/no_destructor.h"
#include "absl/container/flat_hash_map.h"
#include "absl/log/absl_check.h"
#include "absl/status/status.h"
#include "absl/status/statusor.h"
#include "absl/strings/str_cat.h"
#include "cpp/answer.h"

namespace aoc2026 {
namespace {

absl::flat_hash_map<int, SolverFn>& GetRegistry() {
  static absl::NoDestructor<absl::flat_hash_map<int, SolverFn>> reg;
  return *reg;
}

}  // namespace

absl::Status RegisterSolver(int problem, SolverFn fn) {
  if (fn == nullptr) {
    return absl::InvalidArgumentError(
        absl::StrCat("Solver function for problem ", problem, " is null."));
  }

  auto& registry = GetRegistry();
  auto [unused, inserted] = registry.try_emplace(problem, fn);
  if (!inserted) {
    return absl::AlreadyExistsError(
        absl::StrCat("Solver for problem ", problem, " already registered."));
  }

  return absl::OkStatus();
}

absl::StatusOr<SolverFn> GetSolver(int problem) {
  auto& registry = GetRegistry();
  if (auto it = registry.find(problem); it != registry.end()) {
    return it->second;
  }

  return absl::NotFoundError(
      absl::StrCat("Solver for problem ", problem, " not found."));
}

absl::StatusOr<Answer> RunSolver(int problem,
                                 std::span<const std::string> lines) {
  auto solver = GetSolver(problem);
  if (!solver.ok()) {
    return solver.status();
  }
  return (*solver)(lines);
}

namespace internal {

SolverRegistrar::SolverRegistrar(int problem, SolverFn fn) {
  ABSL_QCHECK_OK(RegisterSolver(problem, fn));
}

}  // namespace internal

}  // namespace aoc2026
