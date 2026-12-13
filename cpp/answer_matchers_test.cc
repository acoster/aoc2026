#include "cpp/answer_matchers.h"

#include <optional>

#include "absl/status/status_matchers.h"
#include "absl/status/statusor.h"
#include "cpp/answer.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace aoc2026 {
namespace {

using ::absl_testing::IsOkAndHolds;
using ::testing::_;
using ::testing::Eq;
using ::testing::Gt;
using ::testing::Not;
using ::testing::Optional;

TEST(AnswerMatchersTest, OneArgMatchesPartOneOnly) {
  EXPECT_THAT((Answer{.part_one = 42, .part_two = std::nullopt}), AnswerIs(42));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = 99}), AnswerIs(42));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = 99}), AnswerIs(Gt(40)));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = 99}), AnswerIs(_));
  EXPECT_THAT((Answer{.part_one = 41, .part_two = 99}), Not(AnswerIs(42)));
}

TEST(AnswerMatchersTest, TwoArgsMatchBothParts) {
  EXPECT_THAT((Answer{.part_one = 42, .part_two = 99}), AnswerIs(42, 99));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = std::nullopt}),
              Not(AnswerIs(42, 99)));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = 98}), Not(AnswerIs(42, 99)));
  EXPECT_THAT((Answer{.part_one = 41, .part_two = 99}), Not(AnswerIs(42, 99)));
}

TEST(AnswerMatchersTest, WildcardMatchesEitherPart) {
  EXPECT_THAT((Answer{.part_one = 42, .part_two = std::nullopt}),
              AnswerIs(42, _));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = 99}), AnswerIs(42, _));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = 99}), AnswerIs(_, 99));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = std::nullopt}),
              Not(AnswerIs(_, 99)));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = std::nullopt}),
              AnswerIs(_, _));
}

TEST(AnswerMatchersTest, OptionalAndNestedMatchers) {
  EXPECT_THAT((Answer{.part_one = 42, .part_two = std::nullopt}),
              AnswerIs(42, std::nullopt));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = std::nullopt}),
              AnswerIs(42, Eq(std::nullopt)));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = 99}),
              Not(AnswerIs(42, std::nullopt)));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = 99}),
              AnswerIs(Gt(40), Optional(Gt(90))));
  EXPECT_THAT((Answer{.part_one = 42, .part_two = std::nullopt}),
              Not(AnswerIs(Gt(40), Optional(Gt(90)))));
}

TEST(AnswerMatchersTest, ComposesWithIsOkAndHolds) {
  absl::StatusOr<Answer> ok_answer = Answer{.part_one = 10, .part_two = 20};
  EXPECT_THAT(ok_answer, IsOkAndHolds(AnswerIs(10)));
  EXPECT_THAT(ok_answer, IsOkAndHolds(AnswerIs(10, 20)));
  EXPECT_THAT(ok_answer, IsOkAndHolds(AnswerIs(_, 20)));
}

}  // namespace
}  // namespace aoc2026
