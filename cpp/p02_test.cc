#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "absl/status/status_matchers.h"
#include "cpp/answer_matchers.h"
#include "cpp/registry.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace aoc2026 {
namespace {

using ::absl_testing::IsOkAndHolds;

struct TestCase {
  std::string_view instructions;
  int64_t part_one;
  int64_t part_two;
};

using P02Test = ::testing::TestWithParam<TestCase>;

TEST_P(P02Test, Examples) {
  const TestCase& test_case = GetParam();
  const std::vector<std::string> input = {std::string(test_case.instructions)};
  EXPECT_THAT(RunSolver(2, input),
              IsOkAndHolds(AnswerIs(test_case.part_one, test_case.part_two)));
}

INSTANTIATE_TEST_SUITE_P(, P02Test,
                         ::testing::Values(TestCase{"roygbv", 11, 31},
                                           TestCase{"rvvvbg", 33, 33},
                                           TestCase{"groovyyoyo", 37, 55}));

}  // namespace
}  // namespace aoc2026
