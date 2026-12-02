#include "registry.h"

#include <string>
#include <vector>

#include "cpp/answer.h"
#include "gtest/gtest.h"
#include "absl/status/status_matchers.h"

namespace aoc2026 {
namespace {

TEST(P01Test, Sample) {
  const std::vector<std::string> sample = {
      "57", "57", "55", "57", "76", "78", "57", "45", "43", "78", "43",
      "76", "43", "78", "57", "45", "57", "76", "43", "43", "76",
  };

  auto fn = GetSolver(1);
  ABSL_ASSERT_OK(fn.status());

  const Answer expected{.part_one = 186276, .part_two = 193050};
  EXPECT_THAT((*fn)(sample), absl_testing::IsOkAndHolds(expected));
}

}  // namespace
}  // namespace aoc2026
