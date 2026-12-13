#ifndef AOC2026_CPP_ANSWER_MATCHERS_H_
#define AOC2026_CPP_ANSWER_MATCHERS_H_

#include <concepts>
#include <cstdint>
#include <optional>
#include <utility>

#include "cpp/answer.h"
#include "gmock/gmock.h"

namespace aoc2026 {
namespace internal {

template <typename M>
auto MakePartTwoMatcher(M&& matcher) {
  if constexpr (std::convertible_to<M, std::optional<int64_t>>) {
    return ::testing::Eq(std::optional<int64_t>(std::forward<M>(matcher)));
  } else {
    return std::forward<M>(matcher);
  }
}

}  // namespace internal

template <typename PartOneMatcher>
auto AnswerIs(PartOneMatcher&& part_one_matcher) {
  return ::testing::Field("part_one", &Answer::part_one,
                          std::forward<PartOneMatcher>(part_one_matcher));
}

template <typename PartOneMatcher, typename PartTwoMatcher>
auto AnswerIs(PartOneMatcher&& part_one_matcher,
              PartTwoMatcher&& part_two_matcher) {
  return ::testing::AllOf(
      ::testing::Field("part_one", &Answer::part_one,
                       std::forward<PartOneMatcher>(part_one_matcher)),
      ::testing::Field(
          "part_two", &Answer::part_two,
          internal::MakePartTwoMatcher(
              std::forward<PartTwoMatcher>(part_two_matcher))));
}

}  // namespace aoc2026

#endif  // AOC2026_CPP_ANSWER_MATCHERS_H_
