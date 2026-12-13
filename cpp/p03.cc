#include <ranges>
#include <span>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "absl/status/statusor.h"
#include "cpp/answer.h"
#include "cpp/registry.h"

namespace aoc2026 {
namespace {

struct Coord {
  int x;
  int y;
};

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
    return std::views::iota(std::ranges::begin(r), end) |
           std::views::transform([end](auto it) {
             return std::ranges::subrange(std::ranges::next(it), end) |
                    std::views::transform(
                        [it](const auto& b) { return std::tie(*it, b); });
           }) |
           std::views::join;
  }
};

constexpr PairsFn Pairs;

absl::StatusOr<Answer> Solve(std::span<const std::string> lines) {
  std::vector<Coord> points;

  auto filter_fn = [](const auto& item) { return std::get<1>(item) == '#'; };

  for (const auto& [y, line] : lines | Enumerate) {
    for (auto [x, unused] : line | Enumerate | std::views::filter(filter_fn)) {
      points.push_back(Coord{.x = x, .y = y});
    }
  }

  int axis_aligned = 0;
  int all_squares = 0;
  auto has_point = [lines](const Coord& p) {
    return p.y >= 0 && p.y < static_cast<int>(lines.size()) && p.x >= 0 &&
           p.x < static_cast<int>(lines[p.y].size()) &&
           lines[p.y][p.x] == '#';
  };

  for (const auto& [a, b] : points | Pairs) {
    int dx = b.x - a.x;
    int dy = b.y - a.y;
    if (dx <= 0 || dy < 0) continue;

    Coord c{a.x - dy, a.y + dx};
    Coord d{b.x - dy, b.y + dx};
    if (has_point(c) && has_point(d)) {
      ++all_squares;
      if (dy == 0) ++axis_aligned;
    }
  }

  return Answer{.part_one = axis_aligned, .part_two = all_squares};
}

REGISTER_SOLVER(3, Solve);

}  // namespace
}  // namespace aoc2026
