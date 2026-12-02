#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "absl/flags/flag.h"
#include "absl/flags/parse.h"
#include "absl/log/absl_check.h"
#include "absl/status/statusor.h"
#include "absl/status/status_macros.h"
#include "absl/strings/ascii.h"
#include "absl/strings/str_format.h"
#include "absl/time/clock.h"
#include "absl/time/time.h"
#include "cpp/registry.h"


ABSL_FLAG(std::string, input, "", "Path to the puzzle input file.");
ABSL_FLAG(int, problem, -1, "Problem number.");

namespace aoc2026 {
namespace {
std::filesystem::path ResolveInputPath(std::string_view input) {
  std::filesystem::path path(input);
  if (path.is_absolute() || std::filesystem::exists(path))
    return path;

  if (const char *bwd = std::getenv("BUILD_WORKING_DIRECTORY");
      bwd != nullptr) {
    std::filesystem::path from_bwd = std::filesystem::path(bwd) / path;
    if (std::filesystem::exists(from_bwd))
      return from_bwd;
  }
  return path;
}

std::string FormatRuntime(absl::Duration d) {
  const double seconds = absl::ToDoubleSeconds(d);
  if (seconds >= 1.0) {
    return absl::StrFormat("%.2f s", seconds);
  }
  if (seconds >= 1e-3) {
    return absl::StrFormat("%.2f ms", seconds * 1e3);
  }
  if (seconds >= 1e-6) {
    return absl::StrFormat("%.2f µs", seconds * 1e6);
  }
  return absl::StrFormat("%.2f ns", seconds * 1e9);
}

absl::StatusOr<std::vector<std::string>> ReadInput(std::string_view path, bool strip_lines) {
  const std::filesystem::path input_path = ResolveInputPath(path);
  std::ifstream file(input_path);
  if (!file.is_open()) {
    return absl::FailedPreconditionError(absl::StrCat("Failed to open ", path));
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (strip_lines) {
      absl::StripAsciiWhitespace(&line);
    }
    lines.push_back(std::move(line));
  }

  return lines;
}

absl::Status RunProblem(int problem, std::span<std::string> lines) {
  ABSL_ASSIGN_OR_RETURN(auto solve, GetSolver(problem));
  const absl::Time start = absl::Now();
  ABSL_ASSIGN_OR_RETURN(auto result, solve(lines));
  const absl::Duration elapsed = absl::Now() - start;

  std::cout << result.ToString() << "\n";
  std::cout << "Runtime: " << FormatRuntime(elapsed) << "\n";
  return absl::OkStatus();
}
} // namespace
} // namespace aoc2026

int main(int argc, char *argv[]) {
  absl::ParseCommandLine(argc, argv);
  std::string input_path = absl::GetFlag(FLAGS_input);
  int problem = absl::GetFlag(FLAGS_problem);

  ABSL_CHECK(!input_path.empty()) << "--input must not be empty.";
  std::vector<std::string> input = *aoc2026::ReadInput(  // Crash ok.
    input_path, false);

  ABSL_CHECK_OK(aoc2026::RunProblem(problem, input));
}