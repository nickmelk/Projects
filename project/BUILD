load("@rules_cc//cc:cc_binary.bzl", "cc_binary")

cc_binary(
    name = "diagnostic_client",
    srcs = glob([
        "src/diagnostic_client/**/*.cpp",
        "src/diagnostic_client/**/*.hpp",
        "src/diagnostic_client/**/*.cc",
        "src/diagnostic_client/**/*.h",
    ]),
    copts = [
        "-fdiagnostics-color=always",
        "-std=c++17",
    ],
    deps = [
        "//assessment-3-1/dengine:dengine",
        "@protobuf//:protobuf",
    ],
)
