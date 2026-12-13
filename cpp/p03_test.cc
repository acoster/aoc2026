#include <string>
#include <string_view>
#include <vector>

#include "absl/status/status_matchers.h"
#include "absl/strings/ascii.h"
#include "absl/strings/str_split.h"
#include "cpp/answer_matchers.h"
#include "cpp/registry.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace aoc2026 {
namespace {

using ::absl_testing::IsOkAndHolds;
using ::testing::_;

std::vector<std::string> MakeInput(std::string_view input) {
  return absl::StrSplit(absl::StripAsciiWhitespace(input), "\n");
}

TEST(P03Test, TwoSquares) {
  constexpr std::string_view kInput = R"(
#...#..
.......
..#...#
.......
#...#..
.......
..#...#)";

  EXPECT_THAT(RunSolver(3, MakeInput(kInput)), IsOkAndHolds(AnswerIs(2)));
}

TEST(P03Test, FiveSquares) {
  constexpr std::string_view kInput = R"(
#.#.#
.....
#.#.#
.....
#.#.#)";

  EXPECT_THAT(RunSolver(3, MakeInput(kInput)), IsOkAndHolds(AnswerIs(5)));
}

TEST(P03Test, FinalBoss) {
  constexpr std::string_view kInput = R"(
#######
#######
#######
#######
#######
#######
#######)";

  EXPECT_THAT(RunSolver(3, MakeInput(kInput)), IsOkAndHolds(AnswerIs(_, 196)));
}

TEST(P03Test, ThirtySquares) {
  constexpr std::string_view kInput = R"(
#####
#####
#####
#####
#####)";

  EXPECT_THAT(RunSolver(3, MakeInput(kInput)), IsOkAndHolds(AnswerIs(30)));
}

}  // namespace
}  // namespace aoc2026
