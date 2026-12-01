#ifndef AOC2026_CPP_ANSWER_H_
#define AOC2026_CPP_ANSWER_H_

#include <cstdint>
#include <optional>
#include <string>

#include "absl/strings/str_cat.h"

namespace aoc2026 {

struct Answer {
  int64_t part_one = 0;
  std::optional<int64_t> part_two = std::nullopt;

  bool operator==(const Answer& other) const = default;

  Answer operator+(const Answer& other) const {
    std::optional<int64_t> p2 = std::nullopt;
    if (part_two.has_value() || other.part_two.has_value()) {
      p2 = part_two.value_or(0) + other.part_two.value_or(0);
    }
    return Answer{
        .part_one = part_one + other.part_one,
        .part_two = p2,
    };
  }

  std::string ToString() const {
    if (!part_two) {
      return absl::StrCat("Part one: ", part_one);
    }
    return absl::StrCat("Part one: ", part_one, ", Part two: ", *part_two);
  }

  template <typename Sink>
  friend void AbslStringify(Sink& sink, const Answer& answer) {
    sink.Append(answer.ToString());
  }
};

}  // namespace aoc2026

#endif  // AOC2026_CPP_ANSWER_H_
