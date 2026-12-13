#include <string>
#include <vector>

#include "absl/status/status_matchers.h"
#include "cpp/answer.h"
#include "cpp/registry.h"
#include "gtest/gtest.h"


namespace aoc2026 {
namespace {

using ::absl_testing::IsOkAndHolds;

struct TestCase {
  absl::string_view instructions;
  Answer expected;
};

using P02Test = ::testing::TestWithParam<TestCase>;

TEST_P(P02Test, PartOne) {
  const TestCase test_case = GetParam();

  auto fn = GetSolver(2);
  ABSL_ASSERT_OK(fn.status());

  std::vector<std::string> input = {std::string(test_case.instructions)};
  EXPECT_THAT((*fn)(input), IsOkAndHolds(test_case.expected));
}

INSTANTIATE_TEST_SUITE_P(, P02Test,
                         ::testing::Values(
                           TestCase{"roygbv", Answer(11, 31)},
                           TestCase{"rvvvbg", Answer{33, 33}},
                           TestCase{"groovyyoyo", Answer{37, 55}}));

} // namespace
} // namespace aoc2026
