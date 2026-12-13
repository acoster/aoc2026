#ifndef AOC2026_CPP_REGISTRY_H_
#define AOC2026_CPP_REGISTRY_H_

#include <span>
#include <string>

#include "absl/status/status.h"
#include "absl/status/statusor.h"
#include "cpp/answer.h"

namespace aoc2026 {

using SolverFn = absl::StatusOr<Answer> (*)(std::span<const std::string>);

absl::Status RegisterSolver(int problem, SolverFn fn);
absl::StatusOr<SolverFn> GetSolver(int problem);
absl::StatusOr<Answer> RunSolver(int problem,
                                 std::span<const std::string> lines);

namespace internal {

class SolverRegistrar {
 public:
  SolverRegistrar(int problem, SolverFn fn);
};

}  // namespace internal

}  // namespace aoc2026

#define AOC2026_REGISTER_SOLVER_CONCAT_IMPL(a, b) a##b
#define AOC2026_REGISTER_SOLVER_CONCAT(a, b) \
  AOC2026_REGISTER_SOLVER_CONCAT_IMPL(a, b)

#define REGISTER_SOLVER(problem, fn)                                      \
  [[maybe_unused]] const ::aoc2026::internal::SolverRegistrar             \
      AOC2026_REGISTER_SOLVER_CONCAT(kAoc2026SolverRegistrar_, __LINE__)( \
          problem, fn)

#endif  // AOC2026_CPP_REGISTRY_H_
