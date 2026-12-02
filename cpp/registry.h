#ifndef AOC2026_REGISTRY_H
#define AOC2026_REGISTRY_H

#include "absl/functional/function_ref.h"
#include "absl/status/status.h"
#include "absl/status/statusor.h"
#include "cpp/answer.h"

namespace aoc2026 {

using SolverFn = absl::FunctionRef<absl::StatusOr<Answer>(std::span<const std::string>)>;

absl::Status RegisterSolver(int problem, SolverFn fn);
absl::StatusOr<SolverFn> GetSolver(int problem);

}

#endif //AOC2026_REGISTRY_H
