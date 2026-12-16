load("@rules_cc//cc:cc_library.bzl", "cc_library")

cc_library(
    name = "dengine",
    srcs = glob(["*.cpp"]),
    hdrs = glob(["*.hpp"]),
    copts = [
        "-fdiagnostics-color=always",
        "-Wall",
        "-Wextra",
        "-Wpedantic",
        "-std=c++17",
    ],
    visibility = ["//visibility:public"],
)
