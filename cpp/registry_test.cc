#include "cpp/registry.h"

#include <cstdint>
#include <span>
#include <string>
#include <vector>

#include "absl/status/status.h"
#include "absl/status/status_matchers.h"
#include "absl/status/statusor.h"
#include "cpp/answer.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace aoc2026 {
namespace {

using ::absl_testing::IsOk;
using ::absl_testing::IsOkAndHolds;
using ::absl_testing::StatusIs;

absl::StatusOr<Answer> DummySolver(std::span<const std::string> lines) {
  return Answer{.part_one = static_cast<int64_t>(lines.size()), .part_two = 42};
}

REGISTER_SOLVER(9001, DummySolver);

TEST(RegistryTest, MacroRegistersSolver) {
  const std::vector<std::string> input = {"a", "b", "c"};
  EXPECT_THAT(RunSolver(9001, input),
              IsOkAndHolds(Answer{.part_one = 3, .part_two = 42}));
}

TEST(RegistryTest, RegisterAndGetSolver) {
  ASSERT_THAT(RegisterSolver(9002, DummySolver), IsOk());
  ASSERT_THAT(GetSolver(9002), IsOkAndHolds(DummySolver));
}

TEST(RegistryTest, RejectsDuplicateRegistration) {
  ASSERT_THAT(RegisterSolver(9003, DummySolver), IsOk());
  EXPECT_THAT(RegisterSolver(9003, DummySolver),
              StatusIs(absl::StatusCode::kAlreadyExists));
}

TEST(RegistryTest, RejectsNullSolver) {
  EXPECT_THAT(RegisterSolver(9004, nullptr),
              StatusIs(absl::StatusCode::kInvalidArgument));
}

TEST(RegistryTest, MissingSolverReturnsNotFound) {
  EXPECT_THAT(GetSolver(9999), StatusIs(absl::StatusCode::kNotFound));
  EXPECT_THAT(RunSolver(9999, {}), StatusIs(absl::StatusCode::kNotFound));
}

}  // namespace
}  // namespace aoc2026
