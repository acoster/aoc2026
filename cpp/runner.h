#ifndef AOC2026_CPP_RUNNER_H_
#define AOC2026_CPP_RUNNER_H_

#include <functional>
#include <span>
#include <string>

#include "cpp/answer.h"

namespace aoc2026 {

struct RunnerOptions {
  bool strip_lines = true;
};

using SolveFn = std::function<Answer(std::span<const std::string>)>;

int RunProblem(int argc, char* argv[], const SolveFn& solve,
               RunnerOptions options = {});

}  // namespace aoc2026

#endif  // AOC2026_CPP_RUNNER_H_
