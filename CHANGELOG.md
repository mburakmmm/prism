# Changelog

All notable changes to Prism are documented in this file. Prism follows Semantic Versioning (`MAJOR.MINOR.PATCH`).

## [2.1.0] — 2026-12-08 (Pure-NOX Performance Optimization Pass)

### Changed / Optimized

- `core/color.nox`: Replaced per-pixel `pow(..., 2.4)` in `srgb_to_linear_channel` with a static 256-entry `SRGB_TO_LINEAR_LUT`.
- `core/image.nox`: Converted `ImageView.to_image()` (`Image.crop()`) and `Image.convert_format()` to `Span` row copies/conversions with zero per-pixel `Pixel` allocations.
- `transforms/resize.nox` & `transforms/resample.nox`: Implemented 2-pass separable resampling (`_resize_separable_span`) with precomputed normalized tap weight tables and `Span` row access, plus a `Span` fast path for `NEAREST` (`resize_lanczos3_128_to_64` **13.30×** faster on LLVM, `resize_bilinear_128_to_64` **4.10×** faster vs. `v0.9.9`).
- `composite/layers.nox`: Rewrote `paste_image` and `composite_layers` to composite visible layers onto a single `MutableImage` in-place via `Span` with zero per-layer full-canvas copies (`composite_layers_128x128_4layers` **15.03×** faster on LLVM vs. `v0.9.9`).
- `codecs/deflate.nox`: Added 256-entry `CRC32_TABLE`, `NMAX=5552` chunked `adler32_bytes`, 64-bit `_BitReader` + 9-bit (512-entry) `_HuffmanTable` fast lookup, cached fixed Huffman tables, and 64-bit buffered `_BitWriter` (`png_decode_128x128` **1.63×** faster, `png_encode_128x128` **1.45×** faster).
- `filters/enhance.nox` & `pipeline/parallel.nox`: Updated `apply_lut`, `grayscale`, `invert`, `brightness`, `contrast`, and `_copy_tile_interior` to use `Span` row loops and 256-entry LUTs (`batch_8x64x64_process` **2.50×** faster).

## [2.0.0] — 2026-12-02 (Phase F22 — Mobile Cross-Compilation Verification, Signed Attestation & Optional GPU Backend Interface)

### Added

- `pipeline/gpu_adapter.nox`: Freestanding-compatible optional GPU/compute pipeline interface (`GpuBackendKind`, `GpuCapabilities`, `GpuDispatchPlan`, `GpuPipelineAdapter`) with texture/VRAM budget planning, `strict_gpu` `NativeAdapterError` enforcement, and bit-exact pure-NOX CPU fallback.
- Mobile Cross-Compilation (`docs/compatibility.md`): Verified `ios-arm64` (`Mach-O 64-bit object arm64`, 427 KiB), `ios-simulator-arm64` (`Mach-O 64-bit object arm64`, 383 KiB), and `android-arm64` (`ELF 64-bit LSB relocatable, ARM aarch64`, 501 KiB) object builds via `noxc 2.2.162 --emit-obj`.
- Signed Release Attestation: Ed25519 publisher key registered via `noxc sign` for `v2.0.0` `noxpkg` release attestation.
- `tests/unit/gpu_adapter_test.nox`: Unit tests for GPU capability planning, limit fallback, `strict_gpu` enforcement, and bit-exact CPU fallback parity verified on LLVM and QBE (25/25 suites).

## [1.5.0] — 2026-12-02 (Phase F21 — Perspective Homography, Smart Crop, Bilateral/Otsu/Connected Components & Differential Suite)

### Added

- `transforms/perspective.nox`: Freestanding-compatible 3×3 projective homography (`PerspectiveMatrix3x3`, `from_quad_to_quad` 8×8 Gaussian elimination, `invert`, `map_point`, `perspective_transform` with singularity rejection).
- `transforms/smart_crop.nox`: Freestanding-compatible saliency-based smart crop (`SmartCropRegion`, `find_smart_crop`, `smart_crop`) using Sobel edge magnitude, local saturation, center-bias, and a 2D summed-area table.
- `filters/advanced.nox`: Added `bilateral_filter` (edge-preserving `Span` filter), `otsu_threshold_value`, `otsu_threshold`, and iterative 4/8-connected component labeling (`ConnectedComponent`, `ConnectedComponentsResult`, `connected_components`).
- `tests/unit/perspective_analysis_test.nox` & `tests/differential/sips_diff_test.nox`: Unit and macOS `/usr/bin/sips` differential pixel comparison suites (PNG↔BMP, flip, rotate90 MSE=0.0, resize PSNR >= 25 dB) verified on LLVM and QBE (24/24 suites).

## [1.4.0] — 2026-12-02 (Phase F20 — Opt-In Native Codec C Shims & Performance Optimization)

### Added

- `native/`: Opt-in C11 shim implementation [`native/bindings/prism_native_shim.c`](native/bindings/prism_native_shim.c) implementing [`native/include/prism_native_abi.h`](native/include/prism_native_abi.h) (`libjpeg-turbo`, `libwebp`, `libtiff`), [`native/CMakeLists.txt`](native/CMakeLists.txt), [`native/build.zig`](native/build.zig), and CTest ABI suite [`native/tests/prism_native_test.c`](native/tests/prism_native_test.c) (JPEG, WebP, and TIFF encode/decode round-trips, `setjmp` corrupt recovery, and resource limit checks verified).
- `core/storage.nox`: Added `PixelStorage.row_span(y: int) -> Span` and optimized `fill_all` & `copy_tight_bytes` with `Span` row access.
- `filters/gaussian.nox` & `filters/convolution.nox`: Replaced per-tap `Pixel` allocations with `Span` row access (`3.23×` faster LLVM `gaussian_blur_128x128_r2` vs. `v0.9.9`).
- `pipeline/streaming.nox`: Extended `StreamImageReader` and `StreamImageWriter.create_format` to support 24/32-bit BMP and 8-bit PNG scanline streaming alongside PPM/PGM.
- `tests/unit/streaming_span_test.nox`: Unit and round-trip tests for `row_span`, `Span` filters, and BMP/PNG scanline streaming verified on LLVM and QBE (22/22 suites).

## [1.3.0] — 2026-12-02 (Phase F19 — Pure-NOX TrueType Font Rasterizer, Styled Strokes & Gradients)

### Added

- `draw/ttf.nox`: Freestanding-compatible pure-NOX TrueType (`TTF`) parser (`head`, `hhea`, `hmtx`, `loca`, `glyf`, `cmap` Format 4, `kern` Format 0), UTF-8 decoding, glyph advance/kerning measurement (`measure_ttf_text`), anti-aliased scanline coverage rasterization (`rasterize_ttf_glyph`), multi-line text rendering (`draw_ttf_text`), and deterministic synthetic test font builder (`build_minimal_test_ttf`).
- `draw/vector.nox`: Freestanding-compatible styled vector strokes (`LineCap`, `LineJoin`, `StrokeStyle`, `draw_styled_polyline` with width, dash arrays, butt/round/square caps, miter/round/bevel joins) and multi-stop linear/radial gradients (`GradientStop`, `LinearGradient`, `RadialGradient`, `fill_rect_linear_gradient`, `fill_rect_radial_gradient`, `fill_circle_radial_gradient`).
- `tests/unit/ttf_vector_test.nox`: Deterministic TrueType glyph rasterization, kerning, UTF-8 multi-line layout, styled stroke, and linear/radial gradient tests verified on LLVM and QBE (21/21 suites).

## [1.2.0] — 2026-12-02 (Phase F18 — Pure-NOX ICC v2/v4 Matrix/TRC Color Management & Wide-Gamut)

### Added

- `core/pixel.nox`: Added `ColorSpace.ADOBE_RGB` and `ColorSpace.REC2020`.
- `core/icc.nox`: Freestanding-compatible pure-NOX ICC v2/v4 Matrix/TRC color engine (`Mat3x3`, `bradford_adapt_matrix`, `IccTrc` for identity/gamma/`para` 0..4/`curv` LUT, `IccProfile`, `parse_icc_profile`, `build_minimal_icc_profile`, `transform_rgb_f32_icc`, `convert_image_icc`, `cmyk_pixel_to_rgb`, `convert_cmyk_buffer_to_image`).
- `core/color.nox`: Upgraded `convert_color_space` to perform real D50 PCS Bradford-adapted conversions across `sRGB`, `LinearSRGB`, `DisplayP3`, `AdobeRGB`, `Rec2020`, and embedded `ICC_PROFILE` images.
- `tests/unit/icc_color_test.nox` & `tests/unit/color_metadata_test.nox`: Wide-gamut golden tests, ICC serialize/parse round-trips, CMYK conversion, and 1,000 adversarial ICC profile mutations verified on LLVM and QBE (20/20 suites).

## [1.1.0] — 2026-12-02 (Phase F17 — 16-bit PNG Encode, APNG, Animated WebP Probe & HDR Ops)

### Added

- `codecs/png.nox`: `encode_png16(img16: Image16, opt: EncodeOptions) -> Buffer` supporting `GRAY16`, `RGB16`, and `RGBA16` 16-bit big-endian PNG encoding with adaptive scanline filtering and `iCCP`/`sRGB` support.
- `animation/apng.nox`: Pure-NOX APNG engine (`probe_apng_frame_count`, `decode_apng_animation`, `encode_apng_animation`, `render_apng_frames`) with `acTL`/`fcTL`/`fdAT` sequence validation, disposal/blend mapping, and `ResourceLimits` enforcement.
- `codecs/webp_adapter.nox`: `WebpAnimationProbe` and `probe_webp_animation` for inspecting `VP8X`/`ANIM`/`ANMF` frame counts, loop counts, and total durations in pure NOX.
- `transforms/hdr_ops.nox`: Freestanding-compatible `resize_image16`, `resize_image_f32`, and `gaussian_blur_f32` preserving HDR float32 highlights above `1.0`.
- `tests/codecs/apng_16bit_test.nox`: Unit and round-trip tests verified across LLVM and QBE (19/19 suites).

## [1.0.0] — 2026-12-02 (Phase F16 — Prism 1.0.0 Stable Release)

### Added

- `docs/api.md`: Complete `prism.nox` public API reference and SemVer 1.0.0 stability contract.
- `docs/codecs.md`, `docs/animation.md`, `docs/release-gates.md`: Completed full documentation suite covering magic-byte sniffing, pure-NOX codecs, animation/timeline semantics, and mandatory 1.0.0 release gates.
- `.github/workflows/ci.yml` & `.github/workflows/release.yml`: Expanded example matrix to run all 12 `examples/*.nox` programs.

### Changed

- Promoted `PRISM_VERSION`, `nox.json`, `cli/commands.nox`, and `adapters/ember.nox` to stable `1.0.0`, verified across 18/18 test suites (LLVM & QBE), 55 `--profile freestanding` modules, `wasm32-wasi` (`wasmtime 51.0.0`), `wasm32-freestanding` core subset, and 12/12 compiled examples.

## [0.9.9] — 2026-12-02 (Phase F15 Security Audit, Corpus Fuzzing, Real Machine Benchmarks & RC)

### Added

- `tests/security/security_suite_test.nox`: Adversarial security & mutation suite covering 64-bit checked arithmetic overflows, dimension/decompression bombs across PPM/PGM/BMP/PNG/Zlib/GIF, cyclic EXIF IFD loop termination, private metadata scrubbing, SSRF URL/IP blocking, path traversal confinement, and 2,000 deterministic mutation fuzz iterations.
- `benchmarks/scripts/run_benchmarks.nox`, `benchmarks/README.md`, `benchmarks/perf_baseline.json`, & `docs/performance.md`: Reproducible encode/decode, resize, separable Gaussian blur, multi-layer compositing, and parallel batch throughput benchmarks measured on macOS arm64 (`noxc 2.2.145`, LLVM & QBE).

## [0.9.8] — 2026-12-02 (Phase F14 Portability Matrix: Freestanding, WASM & Platform Verification)

### Added

- `examples/wasm_kernel.nox`: Pure freestanding / WASM image kernel (`ResourceLimits.constrained_wasm()`, resize + Gaussian blur + CRC-32) producing bit-exact `crc=1936478463` across native LLVM, native QBE, and `wasm32-wasi` (`wasmtime 51.0.0`).
- `tests/platforms/portability_test.nox`: Cross-target test suite covering `ResourceLimits.constrained_wasm()` boundaries (32 MiB decoded budget, 4096×4096 max dimensions, 24 frames), pure in-memory pipeline/HDR/GIF/Zlib/Aura round-trips, and `CodecUnavailableError` + pure-NOX header probing for JPEG/WebP/TIFF; verified on native LLVM, QBE, and `wasm32-wasi` (`wasmtime 51.0.0`).
- `docs/compatibility.md` & `docs/nox-limitations.md`: Honest platform matrix (`noxc 2.2.145`, `wasmtime 51.0.0`) covering 55 `--profile freestanding` modules, `wasm32-wasi`, `wasm32-freestanding` (`core/image.nox` 36 KiB subset vs `libm` `pow` boundary), CI-configured Linux/Windows targets, and unverified mobile targets.
- `.github/workflows/ci.yml` & `.github/workflows/release.yml`: Added `wasm32-wasi` and `wasm32-freestanding` build verification steps.

## [0.9.6] — 2026-12-01 (Phase F13 `prism` CLI & NOX Ecosystem Adapters)

### Added

- `cli/options.nox`, `cli/commands.nox`, `cli/main.nox`: Typed `prism` CLI supporting `info`, `convert`, `resize`, `crop`, `strip-metadata`, `batch`, `codecs --list`, and `benchmarks`, with `--dry-run`, safe no-overwrite default (`--overwrite` opt-in), `--max-pixels`/`--max-memory` overrides, and sanitized error reporting.
- `adapters/http.nox`: Default-disabled SSRF-safe remote image fetcher (`HttpFetchPolicy`) enforcing `https://`-only, explicit `allowed_hosts`, local/internal hostname rejection, and non-global IPv4/IPv6 blocking via `nox.ip` and `nox.safehttp`.
- `adapters/nyx.nox`: Nyx web upload adapter with 5 MiB / 100 MP defaults, extension-independent magic-byte sniffing, automatic private EXIF metadata scrubbing, filename sanitization + `safe_join` confinement, responsive variants, and square avatar generation.
- `adapters/aether.nox`, `adapters/ember.nox`, `adapters/aura.nox`: Aether content-negotiated request/response envelope (`AetherMediaErrorCode`), Ember idempotent confined batch job executor, and freestanding-compatible Aura HiDPI `AuraSurfaceBuffer` UI bridge.
- `examples/image_api.nox`, `examples/sprite_sheet.nox` & `tests/integration/cli_ecosystem_test.nox`: End-to-end CLI, Nyx/Aether/Ember/Aura, and SSRF policy tests verified on LLVM and QBE, plus all 11 `examples/*.nox` verified on `noxc 2.2.38`.

## [0.9.4] — 2026-12-01 (Phase F12 High Bit-Depth HDR, 16-bit & Adam7 PNG, Quantization, CLAHE & Canny)

### Added

- `core/hdr.nox`: `Pixel16`, `PixelF32`, `Image16` (`GRAY16`, `RGB16`, `RGBA16` 16-bit unsigned channels), and `ImageF32` (`RGBAF32` 32-bit float channels) with exact 8↔16↔f32 sRGB/linear conversions, exposure (`scale_exposure`, `apply_exposure`), and Reinhard tonemapping (`tonemap_reinhard`).
- `codecs/png.nox`: 16-bit PNG (`bit_depth=16`, color types 0/2/4/6, 16-bit `tRNS`) via `decode_png16` and Adam7 7-pass interlaced PNG (`interlace_method=1`) decoding across both 8-bit and 16-bit streams.
- `filters/quantize.nox`: Median-Cut palette builder (`build_median_cut_palette`) and color quantization (`quantize_with_palette`, `quantize_image`) supporting `DitherMode.NONE`, `DitherMode.FLOYD_STEINBERG`, and `DitherMode.ORDERED_BAYER4`.
- `filters/advanced.nox`: Tile-interpolated Contrast Limited Adaptive Histogram Equalization (`clahe`) and full 4-stage Canny edge detector (`canny_edges`: Gaussian smoothing, Sobel gradients, non-maximum suppression, hysteresis thresholding).
- `tests/unit/advanced_pro_test.nox` & `tests/codecs/png_test.nox`: Comprehensive HDR, 16-bit/Adam7 PNG, Median-Cut/dithering, CLAHE, and Canny unit/golden tests verified on LLVM, QBE, and `--profile freestanding`.

## [0.9.2] — 2026-11-23 (Phase F11 Streaming Scanline I/O, Bounded Disk Spill & Parallel Batch/Tile Execution)

### Added

- `pipeline/streaming.nox`: Windowed `StreamImageReader` (`with` protocol, chunked header parse, `read_scanline_strip`), atomic-commit `StreamImageWriter` (`write_scanline_strip`, `commit`, automatic temp cleanup on `abort` or incomplete stream), and confined `SpillManager` (`nox.path.safe_join`, `max_temp_bytes` quota, `cleanup`).
- `pipeline/parallel.nox`: Deterministic `spawn` + `TaskGroup` parallel tile execution (`execute_tiled_node_parallel`, `execute_pipeline_parallel`) and `BatchProcessor` / `process_batch_images` (`BatchErrorPolicy.FAIL_FAST` and `COLLECT_ERRORS`, `compute_batch_idempotency_key`), verified cleanly under `noxc check --strict-spawn-shared`.
- `examples/batch.nox` & `tests/unit/streaming_parallel_test.nox`: Scanline strip streaming round-trips, partial-commit target preservation, spill quota/traversal enforcement, parallel-vs-sequential bit-exact tile equivalence, and multi-item batch tests verified on LLVM and QBE backends.

## [0.9.0] — 2026-11-23 (Phase F10 Pipeline DAG, Algebraic Planner & Halo-Aware Tile Engine)

### Added

- `pipeline/nodes.nox`, `pipeline/graph.nox`, `pipeline/planner.nox`: Strongly typed immutable `PipelineNode` (`DECODE`, `CONVERT_COLOR`, `ORIENT`, `CROP`, `PAD`, `FLIP`, `ROTATE90`, `RESIZE`, `FILTER`, `COMPOSITE`, `DRAW`, `ENCODE`), immutable `PipelineGraph`, and semantics-preserving `optimize_pipeline` (`Crop+Crop` fusion, `FlipH`/`FlipV` cancellation, `Rotate90` fusion/cancellation, `Invert+Invert` cancellation, `ConvertColor` deduplication, explicit `requires_materialization`).
- `pipeline/tiles.nox`, `pipeline/cache.nox`, `pipeline/executor.nox`: Disjoint `TileRect` partitioner (`DEFAULT_TILE_SIZE = 256`, `compute_tile_grid`), halo-aware `execute_tiled_node` producing bit-exact equivalence across tile boundaries (`box_blur`, `gaussian_blur`, `sharpen`, `sobel`, `median`, point filters), deterministic CRC32-keyed LRU-bounded `PlanCache` (`max_bytes`), and `execute_graph_eager` / `execute_plan` / `execute_pipeline` / `execute_pipeline_cached`.
- `examples/pipeline_demo.nox` & `tests/unit/pipeline_test.nox`: Algebraic planner tests, halo/seam golden equivalence tests, 1,000 pseudo-random valid pipeline eager-vs-lazy equivalence tests, and `PlanCache` LRU eviction tests verified on LLVM, QBE, and `--profile freestanding`.

## [0.8.5] — 2026-11-23 (Phase F9 Animation Model, Timeline Compositor & Pure-NOX GIF Engine)

### Added

- `docs/nox-limitations.md`: Comprehensive field report of empirically verified `noxc 2.2.38` compiler, syntax, stdlib, and freestanding limitations alongside Prism's workarounds.
- `animation/frame.nox` & `animation/timeline.nox`: `DisposalMethod` (`NONE`, `KEEP`, `RESTORE_BACKGROUND`, `RESTORE_PREVIOUS`), `FrameBlend` (`SOURCE`, `OVER`), `Frame`, `Animation` (enforcing `max_frames`, `offset + width/height`, and total `frames * w * h * 4 <= max_decoded_bytes`), delay normalization (`normalize_frame_delay_ms`), and `Timeline.render_frames()` full-canvas frame compositor.
- `codecs/gif.nox` & `animation/gif.nox`: Pure-NOX GIF87a/GIF89a variable-width LSB LZW decompressor & hash-table compressor (`gif_lzw_decompress`, `gif_lzw_compress`), header prober (`probe_gif`), multi-frame/interlaced/GCE/NETSCAPE2.0 decoder (`decode_gif_animation`, `decode_gif`, `render_gif_frames`), and lossless-up-to-255-color / 6x6x6-cube GIF89a encoder (`encode_gif_animation`, `encode_gif`).
- `codecs/registry.nox`, `codecs/reader.nox`, `codecs/writer.nox`, `prism.nox`: Activated GIF probing, decoding, and encoding across `probe`, `decode`, `encode`, and `list_codec_capabilities`.
- `examples/animation_gif.nox` & `tests/codecs/gif_animation_test.nox`: Multi-frame animated GIF showcase and unit/disposal-golden/120-frame/corruption test suite verified on LLVM, QBE, and `--profile freestanding`.

## [0.8.0] — 2026-11-23 (Phase F8 Optional Native Codec Adapters & Pure-NOX Header Probing)

### Added

- `native/include/prism_native_abi.h` & `native/README.md`: Isolated C ABI boundary (`PRISM_NATIVE_ABI_VERSION = 1`) defining `PrismNativeStatus`, `PrismNativeLimits`, fixed 256-byte `PrismNativeError`, matched `PrismNativeBuffer` + `free_fn` deallocator semantics, and JPEG/WebP/TIFF C entrypoints without coupling the default `"source": "nox"` core.
- `docs/native-adapters.md`: Third-party library license matrix (`libjpeg-turbo` IJG/BSD-3-Clause/zlib, `libwebp` BSD-3-Clause, `libtiff` BSD-like), ABI isolation rules, CVE hygiene, and platform distribution matrix.
- `core/options.nox`: Added `EncodeOptions.with_quality`, `EncodeOptions.jpeg_default`, and `EncodeOptions.webp_default` convenience factories.
- `codecs/jpeg_adapter.nox`, `codecs/webp_adapter.nox`, `codecs/tiff_adapter.nox`: Freestanding-compatible pure-NOX container probers (`probe_jpeg` with SOF0–SOF15 parsing & `APP1` EXIF orientation extraction; `probe_webp` covering `VP8 `, `VP8L`, and `VP8X`; `probe_tiff` supporting `II*\0`/`MM\0*` IFD0 tags and cyclic-IFD defense) plus `ResourceLimits`/`EncodeOptions` validation (`JpegSubsampling`, `quality`, `lossless`) and deterministic `CodecUnavailableError` fallback when native backends are absent.
- `codecs/registry.nox`, `codecs/reader.nox`, `codecs/writer.nox`, `prism.nox`: Wired JPEG, WebP, and TIFF probing, decoding, and encoding into `probe`, `decode`, `encode`, and `list_codec_capabilities`.
- `tests/codecs/native_adapters_test.nox`: Full unit, limit, corruption, and capability test suite covering JPEG, WebP, and TIFF adapters on LLVM and QBE backends.

## [0.7.0] — 2026-11-21 (Phase F7 Drawing, Text, Masks & Compositing)

### Added

- `composite/alpha.nox` & `composite/blend.nox`: Porter-Duff compositing modes (`PorterDuffMode`: `SOURCE_OVER`, `DESTINATION_OVER`, `SOURCE_IN`, `SOURCE_OUT`, `XOR`, `PLUS`) and W3C separable blend modes (`BlendMode`: `NORMAL`, `MULTIPLY`, `SCREEN`, `OVERLAY`, `DARKEN`, `LIGHTEN`, `DIFFERENCE`) with opacity support (`composite_pixel_porter_duff`, `composite_porter_duff`, `blend_pixel_mode`, `blend_images`).
- `composite/masks.nox` & `composite/layers.nox`: 8-bit luma/gray mask compositing (`apply_mask`, `masked_composite`), bounds-clipped sub-image pasting (`paste_image`), and multi-layer composition (`Layer`, `composite_layers`).
- `draw/canvas.nox`, `draw/rasterizer.nox`, `draw/shapes.nox`, `draw/paths.nox`: Isolated `Canvas` surface with active clipping rectangle (`set_clip_rect`, `reset_clip`), Bresenham and Xiaolin Wu anti-aliased line rasterizers (`draw_line_bresenham`, `draw_line_aa`), iterative non-recursive queue-based 4-connected `flood_fill`, shapes (`draw_line`, `draw_rect`, `fill_rect`, `draw_rounded_rect`, `fill_rounded_rect`, `draw_circle`, `fill_circle`, `draw_ellipse`, `fill_ellipse`, `fill_polygon`), and paths (`draw_polyline`, `draw_polygon`, `draw_quadratic_bezier`, `draw_cubic_bezier`).
- `draw/text.nox`: Embedded public-domain 8x8 ASCII bitmap font with deterministic `measure_text` and `draw_text` (`TextAlign`: `LEFT`, `CENTER`, `RIGHT`; scale `1..64`; multi-line support).
- `examples/watermark.nox` & `tests/unit/draw_composite_test.nox`: End-to-end product card + watermark badge showcase and unit/golden/clipping/isolation tests verified on both LLVM and QBE backends and under `--profile freestanding`.

## [0.6.0] — 2026-11-21 (Phase F6 Filters, Enhancement & Pixel Kernels)

### Added

- `filters/enhance.nox`: Point enhancement and channel operations (`GrayscaleMode.SRGB_LUMA`, `GrayscaleMode.LINEAR_LUMINANCE`, `grayscale`, `invert`, `threshold`, `posterize`, `solarize`, `brightness`, `contrast`, `saturation`, `gamma_correct`, `apply_lut`, `split_channels`, `merge_channels`).
- `filters/effects.nox`: Photographic effects (`sepia`, `pixelate`, `vignette`), per-channel statistics (`ChannelStats`, `channel_histogram`, `compute_channel_stats`, `histogram_equalize`), image quality comparison metrics (`image_mse`, `image_mae`, `image_psnr`, `image_ssim`), and non-cryptographic perceptual hashes (`average_hash`, `difference_hash`).
- `filters/convolution.nox` & `filters/gaussian.nox`: General odd-sized 2D kernel convolution (`convolve` with `MAX_KERNEL_SIZE = 31` and `BorderMode` support), `gaussian_kernel_1d`, alpha-safe separable 2-pass `box_blur` and `gaussian_blur` (`MAX_BLUR_RADIUS = 32`).
- `filters/sharpen.nox`, `filters/edges.nox`, `filters/median.nox`, `filters/morphology.nox`: `sharpen`, `unsharp_mask`, 3x3 gradient edge detectors (`sobel`, `prewitt`, `laplacian`, `emboss`), non-linear impulse noise filter (`median_filter`), and grayscale/per-channel morphological operators (`erode`, `dilate`, `morphology_open`, `morphology_close`).
- `examples/filters.nox` & `tests/unit/filters_test.nox`: End-to-end filter showcase and unit/golden/boundary tests (including 2-pass separable Gaussian blur vs. 2D reference convolution consistency within 1 LSB and transparent edge halo tests) verified on both LLVM and QBE backends and under `--profile freestanding`.

## [0.5.0] — 2026-11-21 (Phase F5 Color, Alpha & Metadata Hygiene — MVP Complete)

### Added

- `core/color.nox`: Physical linear-light Porter-Duff composition (`blend_source_over_linear`, `blend_images_source_over`), image-level straight ↔ premultiplied alpha conversion (`image_to_premultiplied`, `image_to_straight`), and `convert_color_space` (`SRGB` ↔ `LINEAR_SRGB` with explicit `ColorProfileError` gating for `DISPLAY_P3` / `ICC_PROFILE` / `UNKNOWN`).
- `core/metadata.nox`: Bounded EXIF/TIFF IFD parser (`ExifSummary`, `parse_exif_buffer`) supporting both little-endian (`II*\0`) and big-endian (`MM\0*`) headers, cyclic-IFD pointer attack detection, `max_recursion_depth` enforcement, `build_minimal_exif_orientation`, and `sanitize_exif_buffer` stripping GPS (`0x8825`), Camera Body Serial Number (`0xA431`), MakerNote (`0x927C`), UserComment (`0x9286`), and Artist (`0x013B`) tags.
- `codecs/png.nox`: `eXIf`, `iCCP`, and `tEXt` chunk integration with automatic EXIF orientation normalization (`DecodeOptions.autorotate = True` resetting orientation to `1`), private metadata stripping (`EncodeOptions.strip_private_metadata = True`), and bounded `iCCP` profile carry-through.
- `docs/pixels.md`, `docs/colors.md`, and `tests/unit/color_metadata_test.nox` (verified on both LLVM and QBE backends).

## [0.4.0] — 2026-11-21 (Phase F4 Pure-NOX 8-bit PNG Engine)

### Added

- `codecs/deflate.nox`: Pure-NOX IEEE 802.3 CRC-32 (`crc32_bytes`, `crc32_span`), RFC 1950 Adler-32 (`adler32_bytes`), RFC 1950 Zlib container validator (`CMF`/`FLG`/`FCHECK`/`FDICT` check), RFC 1951 DEFLATE decompressor (`zlib_decompress` supporting Stored Block 0, Fixed Huffman Block 1, Dynamic Huffman Block 2, and strict `max_output_bytes` decompression-bomb cutoff), and RFC 1951 DEFLATE compressor (`zlib_compress` with LZ77 sliding-window hash chain + RLE + Fixed Huffman).
- `codecs/png.nox`: Pure-NOX 8-bit PNG prober (`probe_png`), decoder (`decode_png`, `open_png`), and adaptive-filter encoder (`encode_png`, `save_png`) supporting:
  - Color Type 0 (1/2/4/8-bit Grayscale + optional `tRNS` transparent key),
  - Color Type 2 (8-bit Truecolor RGB + optional `tRNS` transparent key),
  - Color Type 3 (1/2/4/8-bit Indexed Palette `PLTE` + optional `tRNS` alpha table),
  - Color Type 4 (8-bit Grayscale + Alpha),
  - Color Type 6 (8-bit Truecolor RGBA),
  - Scanline Filters 0 (`None`), 1 (`Sub`), 2 (`Up`), 3 (`Average`), and 4 (`Paeth`),
  - Multi-chunk `IDAT` stream assembly, per-chunk CRC-32 verification, and typed errors for 16-bit (`UnsupportedPixelFormatError`) and Adam7 interlaced (`UnsupportedFormatError`) variants.
- `codecs/registry.nox`, `codecs/reader.nox`, `codecs/writer.nox`: Activated PNG probing, decoding, and encoding across `probe`, `decode`, `encode`, `probe_file`, `open_image`, and `save_image`.
- `examples/avatar.nox` & `tests/codecs/png_test.nox`: Full unit, round-trip, scanline filter, decompression bomb, and external macOS `sips`/`file` reader verification.

## [0.3.0] — 2026-11-21 (Phase F3 Geometry & Resampling Engine)

### Added

- `transforms/crop.nox` & `transforms/border.nox`: `CropBoundsPolicy` (`STRICT`, `CLIP`, `PAD`), `crop_image`, `crop_with_policy`, `BorderMode` (`CONSTANT`, `CLAMP`, `MIRROR`, `WRAP`), `sample_with_border`, `pad_image`, and `pad_with_mode`.
- `transforms/flip.nox` & `transforms/rotate.nox`: Exact geometric transformations (`flip_horizontal`, `flip_vertical`, `transpose`, `transverse`, `rotate90`, `rotate180`, `rotate270`), EXIF orientation 1–8 normalizer (`apply_exif_orientation`, `normalize_orientation` with tag reset to prevent double-rotation), and arbitrary-angle rotation (`rotate_arbitrary` with bounding-box expansion and 90-degree fast-path dispatch).
- `transforms/resample.nox` & `transforms/resize.nox`: `ResampleFilter` (`NEAREST`, `BILINEAR`, `BICUBIC`, `LANCZOS2`, `LANCZOS3`, `AREA`) using the `x + 0.5`, `y + 0.5` pixel-center convention, premultiplied-alpha weighting (`alpha_safe=True`) eliminating dark transparent border halos, optional linear-light sRGB resampling (`ResizeOptions.high_quality()`), `ResizeFit` modes (`FILL`, `CONTAIN`, `COVER`, `INSIDE`, `OUTSIDE`), and proportional `thumbnail`.
- `transforms/affine.nox` & `transforms/geometry.nox`: `AffineMatrix2D` (`identity`, `translation`, `scaling`, `rotation_deg`, `invert`) and inverse-mapped `affine_transform` with finite-float (`NaN`/`Inf`) and singular matrix guards.
- `examples/thumbnails.nox`, `tests/unit/geometry_test.nox`, and `tests/golden/resample_golden_test.nox` (metamorphic identities, EXIF orientation 1–8, alpha-halo regression, and 120 golden resampling cases verified on both LLVM and QBE).

## [0.2.0] — 2026-11-21 (Phase F2 Portable Image I/O & Minimal Codec Suite)

### Added

- `codecs/sniff.nox`: Extension-independent magic-byte format detection (`ImageFormat`, `sniff_format`, `format_from_name`, `format_from_extension`) recognizing `PPM` (`P6`), `PGM` (`P5`), `BMP`, `PNG`, `JPEG`, `WEBP`, `GIF`, and `TIFF`, while rejecting ASCII Netpbm `P2`/`P3` with `UnsupportedFormatError`.
- `codecs/bmp.nox`: Pure-NOX 24-bit (`RGB8`) and 32-bit (`RGBA8`) uncompressed BMP (`BI_RGB`) prober, decoder (supporting both bottom-up and top-down negative height headers and 4-byte row padding), and encoder (`probe_bmp`, `decode_bmp`, `encode_bmp`, `open_bmp`, `save_bmp`).
- `codecs/registry.nox`, `codecs/reader.nox`, `codecs/writer.nox`: Unified codec capability table (`CodecCapability`, `list_codec_capabilities`) and byte dispatch (`probe_bytes`, `decode_bytes`, `encode_bytes`, `encode_to_format`) with deterministic `CodecUnavailableError` (for optional native codecs JPEG/WebP/TIFF) and `UnsupportedFormatError`.
- `adapters/memory.nox` & `adapters/file.nox`: Public I/O surface (`probe`, `decode`, `encode`, `probe_file`, `open_image`, `save_image`, `save_image_as`, `open_image_confined`, `save_image_confined`) with `nox.path.safe_join` path traversal protection, no-clobber default, and atomic file replacement.
- `tests/codecs/portable_codecs_test.nox`: End-to-end round-trip tests for 24-bit and 32-bit BMP (including odd row padding and top-down BMP), extension-independent sniffing, no-clobber, atomic preservation on encode failure, and confined path traversal blocking.
- `tests/fuzz/header_fuzz_test.nox`: 10,000-iteration synthetic malformed/truncated/overflowing header fuzz test verified on both LLVM and QBE backends without crashes.

## [0.1.0] — 2026-11-21 (Phase F1 & §29 Initial Autonomous Slice)

### Added

- `core/errors.nox`: Typed exception hierarchy rooted at `PrismError` (`InvalidImageError`, `CorruptDataError`, `UnsupportedFormatError`, `CodecUnavailableError`, `UnsupportedPixelFormatError`, `ColorProfileError`, `ResourceLimitError`, `DimensionError`, `DecodeError`, `EncodeError`, `ImageIOError`, `PipelineError`, `NativeAdapterError`).
- `core/limits.nox`: 64-bit overflow-checked integer arithmetic (`checked_add`, `checked_sub`, `checked_mul`, `checked_stride`, `checked_buffer_size`) and `ResourceLimits` profiles (`default()`, `strict_server()`, `constrained_wasm()`).
- `core/pixel.nox`: `PixelFormat`, `ColorSpace`, `AlphaMode`, and range-checked 8-bit `Pixel` class with BT.709 perceptual luma.
- `core/color.nox`: sRGB ↔ LinearSRGB conversion, straight ↔ premultiplied alpha conversion, and Porter-Duff `source-over` blending.
- `core/metadata.nox` & `core/options.nox`: `ImageMetadata`, `ImageInfo`, `DecodeOptions`, and `EncodeOptions`.
- `core/storage.nox` & `core/image.nox`: `PixelStorage`, immutable `Image`, controlled `MutableImage`, and zero-copy `ImageView` with parent lifetime retention and snapshot isolation.
- `codecs/ppm.nox` & `codecs/pgm.nox`: Netpbm P6 (binary RGB8) and P5 (binary GRAY8) probing, decoding, and atomic/no-clobber encoding.
- `prism.nox`: Stable public facade for `v0.1.0`.
- `examples/create_checkerboard.nox`: 64x64 RGBA8 checkerboard generator with PPM P6 round-trip and synthetic test fixture generation (`tests/fixtures/checkerboard_4x4.ppm`, `tests/fixtures/gradient_4x4.pgm`).
- `tests/unit/core_pixel_test.nox` & `tests/unit/facade_test.nox`: Unit test suite including 2x2 RGBA8 lifecycle, 26 negative security/boundary tests, and 1,000 pseudo-random small image constructor/view property tests verified on both LLVM and QBE backends.

## [0.0.1] — 2026-11-21 (Phase F0 Discovery & NOX 2.2.38 Audit)

### Added

- `nox.json`, `.gitignore`, `LICENSE` (MIT), `SECURITY.md`, `CONTRIBUTING.md`, and cross-platform CI workflows (`.github/workflows/ci.yml`, `.github/workflows/security.yml`).
- `examples/capability_probe.nox`: Verified 16 MiB and 64 MiB `Buffer` allocation, `Span` mutation, `nox.bytes` binary `str` round-trip with NUL and invalid UTF-8 bytes, `nox.binary` endian readers/writers, 64-bit checked arithmetic, `nox.fs` chunked I/O, `nox.path.safe_join` traversal blocking, `spawn` parallel tile workers (`--strict-spawn-shared`), and `lowlevel` `ptr_of` + C FFI `memset` on `noxc 2.2.38` (LLVM and QBE).
- ADR-001 and baseline documentation in `docs/architecture.md`, `docs/capabilities.md`, `docs/nox-compatibility.md`, `docs/roadmap.md`, `docs/security.md`, `tests/fixtures-manifest.json`, and `benchmarks/perf_baseline.json`.
