#include <string>
#include <string_view>
#include <vector>

#include "absl/status/status_matchers.h"
#include "cpp/answer.h"
#include "cpp/registry.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace aoc2026 {
namespace {

using ::absl_testing::IsOkAndHolds;

struct TestCase {
  std::string_view instructions;
  Answer expected;
};

using P02Test = ::testing::TestWithParam<TestCase>;

TEST_P(P02Test, Examples) {
  const TestCase& test_case = GetParam();
  const std::vector<std::string> input = {std::string(test_case.instructions)};
  EXPECT_THAT(RunSolver(2, input), IsOkAndHolds(test_case.expected));
}

INSTANTIATE_TEST_SUITE_P(, P02Test,
                         ::testing::Values(
                             TestCase{"roygbv", Answer{11, 31}},
                             TestCase{"rvvvbg", Answer{33, 33}},
                             TestCase{"groovyyoyo", Answer{37, 55}}));

}  // namespace
}  // namespace aoc2026
