const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});

    const exe = b.addExecutable(.{
        .name = "pong",
        .target = target,
        .optimize = optimize,
    });

    // Add C++ source files
    exe.addCSourceFile(.{
        .file = b.path("src/main.cpp"),
        .flags = &.{
            "-std=c++17",
            "-Wall",
            "-Wextra",
        },
    });

    // Link C++ standard library
    exe.linkLibCpp();

    // Link SFML libraries
    exe.linkSystemLibrary("sfml-graphics");
    exe.linkSystemLibrary("sfml-window");
    exe.linkSystemLibrary("sfml-system");

    // Link TGUI library
    exe.linkSystemLibrary("tgui");

    // Add include paths for headers
    exe.addIncludePath(b.path("src"));

    // Install sprites directory to output
    const install_sprites = b.addInstallDirectory(.{
        .source_dir = b.path("sprites"),
        .install_dir = .bin,
        .install_subdir = "sprites",
    });

    // Install TGUI directory to output
    const install_tgui = b.addInstallDirectory(.{
        .source_dir = b.path("TGUI"),
        .install_dir = .bin,
        .install_subdir = "TGUI",
    });

    b.installArtifact(exe);
    b.getInstallStep().dependOn(&install_sprites.step);
    b.getInstallStep().dependOn(&install_tgui.step);

    // Run step
    const run_cmd = b.addRunArtifact(exe);
    run_cmd.step.dependOn(b.getInstallStep());

    if (b.args) |args| {
        run_cmd.addArgs(args);
    }

    const run_step = b.step("run", "Run the pong game");
    run_step.dependOn(&run_cmd.step);
}
