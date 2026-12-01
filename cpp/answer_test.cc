#include "cpp/answer.h"

#include <optional>

#include "absl/log/absl_check.h"

int main() {
  using aoc2026::Answer;

  ABSL_CHECK_EQ((Answer{0, std::nullopt} + Answer{1, std::nullopt}),
                (Answer{1, std::nullopt}));
  ABSL_CHECK_EQ((Answer{123, std::nullopt} + Answer{0, 123}),
                (Answer{123, 123}));
  ABSL_CHECK_EQ((Answer{10, 20} + Answer{5, 7}), (Answer{15, 27}));
  ABSL_CHECK_EQ((Answer{42, std::nullopt}).ToString(), "Part one: 42");
  ABSL_CHECK_EQ((Answer{42, 99}).ToString(), "Part one: 42, Part two: 99");

  return 0;
}
