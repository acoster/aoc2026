"""Bazel macros for Advent of Code 2026 C++ targets."""

load("@rules_cc//cc:defs.bzl", "cc_library", "cc_test")

def _dedupe(items):
    return list({item: None for item in items}.keys())

def aoc_solver(name, srcs = None, deps = None, test_srcs = None, test_deps = None):
    """Defines a self-registering solver cc_library and its companion cc_test.

    Args:
        name: Base target name (e.g. "p01"). Creates `<name>` and `<name>_test`.
        srcs: Solver source files. Defaults to `[name + ".cc"]`.
        deps: Additional `implementation_deps` for the solver library.
        test_srcs: Test source files. Defaults to `[name + "_test.cc"]` if that
            file exists. Pass `[]` to omit the test target.
        test_deps: Additional `deps` for the test target.
    """
    srcs = [name + ".cc"] if srcs == None else srcs
    test_srcs = native.glob([name + "_test.cc"], allow_empty = True) if test_srcs == None else test_srcs

    cc_library(
        name = name,
        srcs = srcs,
        implementation_deps = _dedupe([
            ":answer",
            ":registry",
            "@abseil-cpp//absl/status:statusor",
        ] + (deps or [])),
        alwayslink = True,
    )

    if test_srcs:
        cc_test(
            name = name + "_test",
            size = "small",
            srcs = test_srcs,
            deps = _dedupe([
                ":" + name,
                ":answer_matchers",
                ":registry",
                "@abseil-cpp//absl/status:status_matchers",
                "@googletest//:gtest",
                "@googletest//:gtest_main",
            ] + (test_deps or [])),
        )
