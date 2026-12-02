#include "cpp/answer.h"

#include <optional>

#include "gtest/gtest.h"

namespace aoc2026 {
namespace {

TEST(AnswerTest, Addition) {
  EXPECT_EQ((Answer{0, std::nullopt} + Answer{1, std::nullopt}),
            (Answer{1, std::nullopt}));
  EXPECT_EQ((Answer{123, std::nullopt} + Answer{0, 123}), (Answer{123, 123}));
  EXPECT_EQ((Answer{10, 20} + Answer{5, 7}), (Answer{15, 27}));
}

TEST(AnswerTest, ToString) {
  EXPECT_EQ((Answer{42, std::nullopt}).ToString(), "Part one: 42");
  EXPECT_EQ((Answer{42, 99}).ToString(), "Part one: 42, Part two: 99");
}

}  // namespace
}  // namespace aoc2026
