#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

#include "absl/container/flat_hash_map.h"
#include "absl/log/absl_check.h"
#include "absl/status/statusor.h"
#include "absl/strings/numbers.h"
#include "cpp/answer.h"
#include "cpp/registry.h"

namespace aoc2026 {
namespace {

absl::StatusOr<Answer> Solve(std::span<const std::string> lines) {
  struct Entry {
    int64_t value = 0;
    int64_t count = 0;
    size_t first_seen = 0;
  };

  absl::flat_hash_map<int64_t, size_t> index_by_value;
  std::vector<Entry> entries;
  entries.reserve(lines.size());

  for (size_t i = 0; i < lines.size(); ++i) {
    int64_t value = 0;
    ABSL_CHECK(absl::SimpleAtoi(lines[i], &value))
        << "Invalid integer on line " << i << ": " << lines[i];

    auto [it, inserted] = index_by_value.emplace(value, entries.size());
    if (inserted) {
      entries.push_back(Entry{.value = value, .count = 1, .first_seen = i});
    } else {
      ++entries[it->second].count;
    }
  }

  std::ranges::sort(entries, [](const Entry& a, const Entry& b) {
    if (a.count != b.count) {
      return a.count > b.count;
    }
    return a.first_seen < b.first_seen;
  });

  int64_t part_one = 1;
  for (size_t i = 0; i < std::min<size_t>(3, entries.size()); ++i) {
    part_one *= entries[i].value;
  }

  int64_t part_two = 1;
  const size_t start = entries.size() > 3 ? entries.size() - 3 : 0;
  for (size_t i = start; i < entries.size(); ++i) {
    part_two *= entries[i].value;
  }

  return Answer{.part_one = part_one, .part_two = part_two};
}

REGISTER_SOLVER(1, Solve);

}  // namespace
}  // namespace aoc2026
