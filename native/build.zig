const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});

    const have_jpeg = b.option(bool, "jpeg", "Enable libjpeg/libjpeg-turbo") orelse false;
    const have_webp = b.option(bool, "webp", "Enable libwebp") orelse false;
    const have_tiff = b.option(bool, "tiff", "Enable libtiff") orelse false;

    const lib = b.addLibrary(.{
        .name = "prism_native",
        .linkage = .dynamic,
        .root_module = b.createModule(.{
            .target = target,
            .optimize = optimize,
            .link_libc = true,
        }),
    });

    lib.root_module.addIncludePath(b.path("include"));
    lib.root_module.addCSourceFile(.{
        .file = b.path("bindings/prism_native_shim.c"),
        .flags = &.{
            "-std=c11",
            if (have_jpeg) "-DPRISM_HAVE_JPEG=1" else "-DPRISM_HAVE_JPEG=0",
            if (have_webp) "-DPRISM_HAVE_WEBP=1" else "-DPRISM_HAVE_WEBP=0",
            if (have_tiff) "-DPRISM_HAVE_TIFF=1" else "-DPRISM_HAVE_TIFF=0",
        },
    });

    if (have_jpeg) lib.root_module.linkSystemLibrary("jpeg", .{});
    if (have_webp) lib.root_module.linkSystemLibrary("webp", .{});
    if (have_tiff) lib.root_module.linkSystemLibrary("tiff", .{});

    b.installArtifact(lib);
}
