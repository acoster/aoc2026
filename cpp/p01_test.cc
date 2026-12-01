#include "cpp/p01.h"

#include <string>
#include <vector>

#include "absl/log/absl_check.h"
#include "cpp/answer.h"

int main() {
  const std::vector<std::string> sample = {
      "57", "57", "55", "57", "76", "78", "57", "45", "43", "78", "43",
      "76", "43", "78", "57", "45", "57", "76", "43", "43", "76",
  };

  const aoc2026::Answer expected{.part_one = 186276, .part_two = 193050};
  ABSL_CHECK_EQ(aoc2026::p01::Solve(sample), expected);
  return 0;
}
