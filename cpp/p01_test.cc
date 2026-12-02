#include "cpp/p01.h"

#include <string>
#include <vector>

#include "cpp/answer.h"
#include "gtest/gtest.h"

namespace aoc2026::p01 {
namespace {

TEST(P01Test, Sample) {
  const std::vector<std::string> sample = {
      "57", "57", "55", "57", "76", "78", "57", "45", "43", "78", "43",
      "76", "43", "78", "57", "45", "57", "76", "43", "43", "76",
  };

  const Answer expected{.part_one = 186276, .part_two = 193050};
  EXPECT_EQ(Solve(sample), expected);
}

}  // namespace
}  // namespace aoc2026::p01
