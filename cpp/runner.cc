#include "cpp/runner.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "absl/flags/flag.h"
#include "absl/flags/parse.h"
#include "absl/strings/ascii.h"
#include "absl/strings/str_format.h"
#include "absl/time/clock.h"
#include "absl/time/time.h"

ABSL_FLAG(std::string, input, "", "Path to the puzzle input file.");

namespace aoc2026 {
namespace {

std::filesystem::path ResolveInputPath(const std::string& input) {
  std::filesystem::path path(input);
  if (path.is_absolute() || std::filesystem::exists(path)) {
    return path;
  }
  if (const char* bwd = std::getenv("BUILD_WORKING_DIRECTORY"); bwd != nullptr) {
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

}  // namespace

int RunProblem(int argc, char* argv[], const SolveFn& solve,
               RunnerOptions options) {
  absl::ParseCommandLine(argc, argv);

  const std::string input_flag = absl::GetFlag(FLAGS_input);
  if (input_flag.empty()) {
    std::cerr << "Error: --input flag is required.\n";
    return 1;
  }

  const std::filesystem::path input_path = ResolveInputPath(input_flag);
  std::ifstream file(input_path);
  if (!file.is_open()) {
    std::cerr << "Failed to open " << input_flag << "\n";
    return 1;
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (options.strip_lines) {
      absl::StripAsciiWhitespace(&line);
    }
    lines.push_back(std::move(line));
  }

  const absl::Time start = absl::Now();
  const Answer result = solve(lines);
  const absl::Duration elapsed = absl::Now() - start;

  std::cout << result.ToString() << "\n";
  std::cout << "Runtime: " << FormatRuntime(elapsed) << "\n";
  return 0;
}

}  // namespace aoc2026
