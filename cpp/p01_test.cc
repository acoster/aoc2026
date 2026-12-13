#include <string>
#include <vector>

#include "absl/status/status_matchers.h"
#include "cpp/answer_matchers.h"
#include "cpp/registry.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace aoc2026 {
namespace {

using ::absl_testing::IsOkAndHolds;

TEST(P01Test, Sample) {
  const std::vector<std::string> sample = {
      "57", "57", "55", "57", "76", "78", "57", "45", "43", "78", "43",
      "76", "43", "78", "57", "45", "57", "76", "43", "43", "76",
  };

  EXPECT_THAT(RunSolver(1, sample), IsOkAndHolds(AnswerIs(186276, 193050)));
}

}  // namespace
}  // namespace aoc2026
