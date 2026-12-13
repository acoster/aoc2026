#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "absl/flags/flag.h"
#include "absl/flags/parse.h"
#include "absl/status/status.h"
#include "absl/status/status_macros.h"
#include "absl/status/statusor.h"
#include "absl/strings/ascii.h"
#include "absl/strings/str_cat.h"
#include "absl/strings/str_format.h"
#include "absl/time/clock.h"
#include "absl/time/time.h"
#include "cpp/answer.h"
#include "cpp/registry.h"

ABSL_FLAG(std::string, input, "", "Path to the puzzle input file.");
ABSL_FLAG(int, problem, -1, "Problem number.");

namespace aoc2026 {
namespace {

std::filesystem::path ResolveInputPath(std::string_view input) {
  std::filesystem::path path(input);
  if (path.is_absolute() || std::filesystem::exists(path)) {
    return path;
  }

  if (const char* bwd = std::getenv("BUILD_WORKING_DIRECTORY");
      bwd != nullptr) {
    std::filesystem::path from_bwd = std::filesystem::path(bwd) / path;
    if (std::filesystem::exists(from_bwd)) {
      return from_bwd;
    }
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

absl::StatusOr<std::vector<std::string>> ReadInput(std::string_view path,
                                                   bool strip_lines) {
  const std::filesystem::path input_path = ResolveInputPath(path);
  std::ifstream file(input_path);
  if (!file.is_open()) {
    return absl::FailedPreconditionError(
        absl::StrCat("Failed to open ", path));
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

absl::Status RunProblem(int problem, std::string_view input_path) {
  if (input_path.empty()) {
    return absl::InvalidArgumentError("--input must not be empty.");
  }
  if (problem <= 0) {
    return absl::InvalidArgumentError("--problem must be a positive integer.");
  }

  ABSL_ASSIGN_OR_RETURN(SolverFn solve, GetSolver(problem));
  ABSL_ASSIGN_OR_RETURN(std::vector<std::string> lines,
                        ReadInput(input_path, /*strip_lines=*/false));

  const absl::Time start = absl::Now();
  ABSL_ASSIGN_OR_RETURN(Answer result, solve(lines));
  const absl::Duration elapsed = absl::Now() - start;

  std::cout << result.ToString() << "\n";
  std::cout << "Runtime: " << FormatRuntime(elapsed) << "\n";
  return absl::OkStatus();
}

}  // namespace
}  // namespace aoc2026

int main(int argc, char* argv[]) {
  absl::ParseCommandLine(argc, argv);
  const absl::Status status = aoc2026::RunProblem(
      absl::GetFlag(FLAGS_problem), absl::GetFlag(FLAGS_input));
  if (!status.ok()) {
    std::cerr << status << "\n";
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
