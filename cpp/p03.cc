#include <array>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <utility>

#include "absl/status/status.h"
#include "absl/status/statusor.h"
#include "cpp/answer.h"
#include "absl/container/btree_map.h"
#include "absl/container/btree_set.h"
#include "cpp/registry.h"

namespace aoc2026 {
namespace {

struct EnumerateFn : std::ranges::range_adaptor_closure<EnumerateFn> {
  template <typename T>
  constexpr auto operator()(T&& r) const
      requires std::ranges::viewable_range<T>
  {
    if constexpr (std::ranges::sized_range<T>) {
      const auto n = static_cast<int>(std::ranges::size(r));
      return std::views::zip(std::views::iota(0, n), std::forward<T>(r));
    } else {
      return std::views::zip(std::views::iota(0), std::forward<T>(r));
    }
  }
};

constexpr EnumerateFn Enumerate;

struct PairsFn : std::ranges::range_adaptor_closure<PairsFn> {
  template <typename R>
  constexpr auto operator()(R&& r) const
      requires(std::ranges::forward_range<R> && std::ranges::borrowed_range<R>)
  {
    auto end = std::ranges::end(r);
    return std::views::iota(std::ranges::begin(r), end)
         | std::views::transform([end](auto it) {
             return std::ranges::subrange(std::ranges::next(it), end)
                  | std::views::transform([it](const auto& b) {
                      return std::tie(*it, b);
                    });
           })
         | std::views::join;
  }
};

constexpr PairsFn Pairs;

absl::StatusOr<Answer> Solve(std::span<const std::string> lines) {
  // matrix, x-major
  absl::btree_map<int, absl::btree_set<int>> points;

  auto filter_fn = [](const auto& item) {
    return std::get<1>(item) == '#';
  };

  for (const auto& [y, line] : lines | Enumerate) {
    for (auto [x, unused] : line | Enumerate | std::views::filter(filter_fn)) {
      points[x].insert(y);
    }
  }

  // Naïve approach: for each pair (x0, y0) and (x1, y1), check if there are pairs
  // (x0 + delta, y0) and (x0 + delta, y0 + delta)
  int squares = 0;
  for (const auto& [y, column] : points ) {
    for (auto [x0, x1] : column | Pairs) {
      int delta = x1 - x0;
      auto it = points.find(y + delta);
      if (it == points.end()) continue;

      if (it->second.contains(x0) && it->second.contains(x1)) squares++;
    }
  }

  return Answer{.part_one =  squares};
}

REGISTER_SOLVER(3, Solve);

}  // namespace
}  // namespace aoc2026
