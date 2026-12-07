# Prism Capabilities Matrix

> **Verified with:** `noxc 2.2.162` (`/Users/melihburakmemis/.nox-lang/bin/noxc`)  
> **Host verified:** macOS arm64 (Apple Silicon) — LLVM, QBE, `ios-arm64`, `android-arm64`, `wasm32-wasi` (`wasmtime 51.0.0`), Freestanding  
> **Date:** 2026-12-08  
> **Active Release:** `v2.1.0` (Phases F0–F22 + Performance Pass Complete)

## 1. Core Pixel, I/O, Geometry, PNG, Color/Metadata, Filter, Drawing, GIF, Pipeline, Streaming, HDR, CLI & Adapters (`v0.9.6`)

| Capability | Status | Module | Backends Verified | Notes |
|---|---|---|---|---|
| Typed Error Hierarchy (`PrismError` + 13 subclasses) | **VERIFIED** | `core/errors.nox` | LLVM, QBE, Freestanding | Catchable by specific class or `PrismError` base |
| 64-bit Checked Arithmetic (`checked_add/sub/mul/stride/buffer_size`) | **VERIFIED** | `core/limits.nox` | LLVM, QBE, Freestanding | Prevents signed `int` wrap-around before allocation |
| Configurable `ResourceLimits` (`default`, `strict_server`, `constrained_wasm`) | **VERIFIED** | `core/limits.nox` | LLVM, QBE, Freestanding | Enforces width, height, pixels, decoded bytes, input/output/metadata budgets |
| `PixelFormat` (`GRAY8`, `RGB8`, `RGBA8`, `GRAY16`, `RGB16`, `RGBA16`, `RGBAF32`) | **VERIFIED** | `core/pixel.nox`, `core/hdr.nox` | LLVM, QBE, Freestanding | `Image16` (16-bit) & `ImageF32` (HDR float32 + exposure + Reinhard tonemap) verified |
| `Image` (Immutable), `MutableImage`, `ImageView` (Zero-copy view) | **VERIFIED** | `core/image.nox` | LLVM, QBE, Freestanding | Snapshot isolation and parent storage lifetime preservation verified |
| sRGB ↔ LinearSRGB, DisplayP3/AdobeRGB/Rec2020, ICC v2/v4 Matrix/TRC & CMYK | **VERIFIED** | `core/color.nox`, `core/icc.nox` | LLVM, QBE, Freestanding | `convert_color_space`, `parse_icc_profile`, `build_minimal_icc_profile`, `bradford_adapt_matrix`, `convert_image_icc`, `cmyk_pixel_to_rgb` |
| Bounded EXIF Parser, Cyclic-IFD Guard, GPS/Serial Strip & ICC Carry | **VERIFIED** | `core/metadata.nox` | LLVM, QBE, Freestanding | `parse_exif_buffer`, `sanitize_exif_buffer`, `build_minimal_exif_orientation` |
| Extension-Independent Magic-Byte Sniffing (`sniff_format`) | **VERIFIED** | `codecs/sniff.nox` | LLVM, QBE, Freestanding | Detects PPM, PGM, BMP, PNG, JPEG, WebP, GIF, TIFF magic bytes |
| Safe File & Memory I/O Adapters (`open_image`, `save_image`, `safe_join`) | **VERIFIED** | `adapters/file.nox`, `adapters/memory.nox` | LLVM, QBE | Atomic write, no-clobber default, and confined path traversal blocking |
| Crop & Border Padding (`STRICT`, `CLIP`, `PAD`; `CONSTANT`, `CLAMP`, `MIRROR`, `WRAP`) | **VERIFIED** | `transforms/crop.nox`, `transforms/border.nox` | LLVM, QBE, Freestanding | Exact sub-region extraction and 4-mode border extension |
| Flip, Transpose, Rotate (`90`/`180`/`270`/arbitrary) & EXIF Orientation 1–8 | **VERIFIED** | `transforms/flip.nox`, `transforms/rotate.nox` | LLVM, QBE, Freestanding | Exact 90-degree fast-paths, orientation tag reset, and expanded arbitrary rotation |
| Resampling (`NEAREST`, `BILINEAR`, `BICUBIC`, `LANCZOS2`, `LANCZOS3`, `AREA`) & Fit Modes (`FILL`, `CONTAIN`, `COVER`, `INSIDE`, `OUTSIDE`, `thumbnail`) | **VERIFIED** | `transforms/resample.nox`, `transforms/resize.nox` | LLVM, QBE, Freestanding | `x+0.5` pixel-center convention, alpha-halo prevention, and optional linear-light mode |
| 2D Affine Transform (`AffineMatrix2D`, `affine_transform`) | **VERIFIED** | `transforms/affine.nox` | LLVM, QBE, Freestanding | Invertible 2x3 matrix with NaN/Inf and singularity rejection |
| Point Enhancement, Effects, Quality Metrics (MSE/MAE/PSNR/SSIM) & Perceptual Hashes | **VERIFIED** | `filters/enhance.nox`, `filters/effects.nox` | LLVM, QBE, Freestanding | `grayscale`, `invert`, `threshold`, `posterize`, `solarize`, `brightness`, `contrast`, `saturation`, `gamma_correct`, `apply_lut`, `split_channels`, `merge_channels`, `sepia`, `pixelate`, `vignette`, `compute_channel_stats`, `histogram_equalize`, `image_psnr`, `image_ssim`, `average_hash`, `difference_hash` |
| 2D Convolution, Separable Gaussian/Box Blur, Sharpen, Edges, Median & Morphology | **VERIFIED** | `filters/convolution.nox`, `filters/gaussian.nox`, `filters/sharpen.nox`, `filters/edges.nox`, `filters/median.nox`, `filters/morphology.nox` | LLVM, QBE, Freestanding | `convolve`, `gaussian_blur`, `box_blur`, `sharpen`, `unsharp_mask`, `sobel`, `prewitt`, `laplacian`, `emboss`, `median_filter`, `erode`, `dilate`, `morphology_open`, `morphology_close` |
| Porter-Duff Modes, W3C Blend Modes, 8-Bit Masking & Multi-Layer Compositing | **VERIFIED** | `composite/alpha.nox`, `composite/blend.nox`, `composite/masks.nox`, `composite/layers.nox` | LLVM, QBE, Freestanding | `PorterDuffMode` (6 modes), `BlendMode` (7 modes), `apply_mask`, `masked_composite`, `paste_image`, `Layer`, `composite_layers` |
| 2D Canvas, Shapes, Bezier Paths, Anti-Aliased Lines, Iterative Flood Fill, Embedded Bitmap & TrueType (TTF) Fonts, Styled Strokes & Gradients | **VERIFIED** | `draw/canvas.nox`, `draw/rasterizer.nox`, `draw/shapes.nox`, `draw/paths.nox`, `draw/text.nox`, `draw/ttf.nox`, `draw/vector.nox` | LLVM, QBE, Freestanding | `Canvas` clipping, `draw_line_aa`, iterative `flood_fill`, rect/rounded-rect/circle/ellipse/polygon/Bezier, 8x8 font & TrueType (`parse_ttf_font`, `rasterize_ttf_glyph`, `draw_ttf_text` with UTF-8 + kerning), `StrokeStyle` (width/dash/cap/join) & `LinearGradient`/`RadialGradient` |
| Pure-NOX Zlib (RFC 1950), DEFLATE (RFC 1951), CRC-32 & Adler-32 | **VERIFIED** | `codecs/deflate.nox` | LLVM, QBE, Freestanding | Stored (BTYPE 0), Fixed Huffman (BTYPE 1), Dynamic Huffman (BTYPE 2) + LZ77 compressor |
| Pure-NOX 8-bit & 16-bit PNG Engine (`probe_png`, `decode_png`, `decode_png16`, `encode_png`) | **VERIFIED** | `codecs/png.nox` | LLVM, QBE | Color Types 0, 2, 3 (`PLTE`+`tRNS`), 4, 6; 8-bit & 16-bit; Adam7 7-pass interlace; Scanline Filters 0–4; `eXIf`/`iCCP`/`tEXt` hygiene & autorotate |
| Pure-NOX Header Probing & Opt-In C ABI Boundary (JPEG, WebP, TIFF) | **VERIFIED** | `codecs/jpeg_adapter.nox`, `codecs/webp_adapter.nox`, `codecs/tiff_adapter.nox`, `native/include/prism_native_abi.h` | LLVM, QBE, Freestanding | Pure-NOX `probe_jpeg`/`probe_webp`/`probe_tiff`, option/limit validation & `CodecUnavailableError` fallback when native backends are disabled |
| Animation Timeline & Pure-NOX GIF87a/GIF89a LZW Engine | **VERIFIED** | `animation/frame.nox`, `animation/timeline.nox`, `animation/gif.nox`, `codecs/gif.nox` | LLVM, QBE, Freestanding | `Frame`, `Animation`, `Timeline.render_frames()`, disposal `0..3`, transparency, `NETSCAPE2.0` loop, LZW encode/decode, `max_frames` & budget checks |
| Pipeline DAG, Algebraic Planner, Halo-Aware Tiling & LRU Cache | **VERIFIED** | `pipeline/nodes.nox`, `pipeline/graph.nox`, `pipeline/planner.nox`, `pipeline/tiles.nox`, `pipeline/cache.nox`, `pipeline/executor.nox` | LLVM, QBE, Freestanding | `PipelineGraph`, `optimize_pipeline`, `execute_tiled_node`, `PlanCache` (`max_bytes` LRU), 1,000 random pipeline equivalence verified |
| Windowed Scanline Streaming, Confined SpillManager & Parallel Spawn Batch/Tiles | **VERIFIED** | `pipeline/streaming.nox`, `pipeline/parallel.nox` | LLVM, QBE (`--strict-spawn-shared`) | `StreamImageReader`/`StreamImageWriter` (`PPM`/`PGM`/`BMP`/`PNG`, `with` protocol, atomic commit), `SpillManager` (`max_temp_bytes`), `execute_tiled_node_parallel`, `BatchProcessor` |
| Median-Cut Quantization, Dithering, CLAHE & Canny Edge Detection | **VERIFIED** | `filters/quantize.nox`, `filters/advanced.nox` | LLVM, QBE, Freestanding | `build_median_cut_palette`, `quantize_image` (`NONE`/`FLOYD_STEINBERG`/`ORDERED_BAYER4`), `clahe`, `canny_edges` |
| `prism` CLI (`info`, `convert`, `resize`, `crop`, `strip-metadata`, `batch`, `codecs`, `benchmarks`) | **VERIFIED** | `cli/options.nox`, `cli/commands.nox`, `cli/main.nox` | LLVM, QBE (`cli/options.nox` Freestanding) | `--dry-run`, no-overwrite default (`--overwrite`), `--max-pixels`, `--max-memory`, sanitized errors |
| NOX Ecosystem Adapters (Nyx, Aether, Ember, Aura, SSRF-Safe HTTP) | **VERIFIED** | `adapters/nyx.nox`, `adapters/aether.nox`, `adapters/ember.nox`, `adapters/aura.nox`, `adapters/http.nox` | LLVM, QBE (`adapters/aura.nox` Freestanding) | 5 MiB / 100 MP Nyx upload guard, Aether content negotiation, Ember idempotency, Aura HiDPI surface, default-off SSRF-safe HTTPS fetch |

## 2. Codec Support Matrix (`v0.8.5`)

| Format | Probe | Decode | Encode | Implementation | Phase / Status |
|---|---|---|---|---|---|
| **PPM (P6 binary RGB8)** | **VERIFIED** | **VERIFIED** | **VERIFIED** | Pure NOX (`codecs/ppm.nox`) | F1–F2 / `v0.8.5` |
| **PGM (P5 binary GRAY8)** | **VERIFIED** | **VERIFIED** | **VERIFIED** | Pure NOX (`codecs/pgm.nox`) | F1–F2 / `v0.8.5` |
| **BMP (24/32-bit uncompressed BI_RGB)** | **VERIFIED** | **VERIFIED** | **VERIFIED** | Pure NOX (`codecs/bmp.nox`) | F2 / `v0.8.5` (bottom-up & top-down, 4-byte padding) |
| **PNG (8-bit Gray/RGB/RGBA/Palette+tRNS)** | **VERIFIED** | **VERIFIED** | **VERIFIED** | Pure NOX (`codecs/png.nox`, `codecs/deflate.nox`) | F4–F5 / `v0.8.5` (includes `eXIf` autorotate, private metadata strip & `iCCP` carry) |
| **GIF (still/animated GIF87a/GIF89a)** | **VERIFIED** | **VERIFIED** | **VERIFIED** | Pure NOX (`codecs/gif.nox`, `animation/timeline.nox`) | F9 / `v0.8.5` (LZW, GCE disposal 0..3, transparency, `NETSCAPE2.0` loop) |
| **JPEG (baseline)** | **VERIFIED** | Opt-in Native ABI | Opt-in Native ABI | Pure NOX probe (`codecs/jpeg_adapter.nox`) + C ABI | F8 / `v0.8.5` (`probe_jpeg` active; decode/encode raise `CodecUnavailableError` without native backend) |
| **WebP (VP8/VP8L/VP8X)** | **VERIFIED** | Opt-in Native ABI | Opt-in Native ABI | Pure NOX probe (`codecs/webp_adapter.nox`) + C ABI | F8 / `v0.8.5` (`probe_webp` active; decode/encode raise `CodecUnavailableError` without native backend) |
| **TIFF (baseline LE/BE)** | **VERIFIED** | Opt-in Native ABI | Opt-in Native ABI | Pure NOX probe (`codecs/tiff_adapter.nox`) + C ABI | F8 / `v0.8.5` (`probe_tiff` active; decode/encode raise `CodecUnavailableError` without native backend) |

## 3. Platform & Backend Verification Status

| Target / Profile | Core, Transform, Metadata & DEFLATE Kernels | File I/O (`PPM`/`PGM`/`BMP`/`PNG`/`GIF`) | Concurrency (`spawn`) | Status |
|---|---|---|---|---|
| **macOS arm64 (LLVM)** | **VERIFIED** | **VERIFIED** | **VERIFIED** | 25 test suites passed (`noxc 2.2.162`) + CTest native ABI + macOS `sips` differential + real benchmarks (`docs/performance.md`) |
| **macOS arm64 (QBE)** | **VERIFIED** | **VERIFIED** | **VERIFIED** | 25 test suites passed (`noxc 2.2.162`) + macOS `sips` differential + real benchmarks (`docs/performance.md`) |
| **iOS & Android (`ios-arm64`, `android-arm64`)** | **VERIFIED (CROSS-COMPILE)** | Excluded | N/A | `--emit-obj` builds `Mach-O arm64` & `ELF aarch64` (`docs/compatibility.md`) |
| **Freestanding (`--profile freestanding`)** | **VERIFIED** (57 pure modules incl. `core/*`, `transforms/*`, `filters/*`, `composite/*`, `draw/*`, `animation/*`, `pipeline/{nodes,graph,planner,tiles,cache,executor}`, `cli/options.nox`, `adapters/aura.nox`, `examples/wasm_kernel.nox`) | N/A (No OS FS) | N/A | 57 pure modules pass freestanding type-check |
| **WASM (`wasm32-wasi`)** | **VERIFIED** (`examples/wasm_kernel.nox` + `tests/platforms/portability_test.nox`) | In-memory / WASI | N/A | Bit-exact `crc=1936478463` & `portability_test-ok` on `wasmtime 51.0.0` |
| **WASM (`wasm32-freestanding`)** | **VERIFIED (SUBSET)** (`core/image.nox` 36 KiB `.wasm`) | Excluded | N/A | `nox.mathx.pow` ops require `wasm32-wasi` `libm` |
| **Linux x64 / arm64** | CI Configured | CI Configured | CI Configured | `NOT VERIFIED` locally (workflow in `.github/workflows/ci.yml`) |
| **Windows x64** | CI Configured | CI Configured | CI Configured | `NOT VERIFIED` locally (workflow in `.github/workflows/ci.yml`) |
