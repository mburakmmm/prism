# Prism Platform & Target Compatibility Matrix

> **Verified Compiler:** `noxc 2.2.162` (`/Users/melihburakmemis/.nox-lang/bin/noxc`)  
> **Host Environment:** macOS arm64 (Apple Silicon)  
> **WASM Runtime:** `wasmtime 51.0.0` (`/opt/homebrew/bin/wasmtime`)  
> **Audit Date:** 2026-12-02 (`v2.0.0`)

This document records **only empirically verified** platform, backend, and profile behavior. Unverified targets are marked honestly as `NOT VERIFIED` or `CI CONFIGURED (NOT VERIFIED LOCALLY)`.

---

## 1. Platform & Target Matrix

| Target / Profile | Core, Transforms, Filters, Draw, GIF & Pipeline | File / CLI / HTTP Adapters | Execution / Build Verification | Status |
|---|---|---|---|---|
| **macOS arm64 (LLVM)** | All pure modules | All (`adapters/*`, `cli/*`) | `noxc test` -> **25 passed, 0 failed**; 12/12 `examples/*.nox` pass; `wasm_kernel.nox` -> `crc=1936478463` | **VERIFIED** |
| **macOS arm64 (QBE)** | All pure modules | All (`adapters/*`, `cli/*`) | `noxc test --backend qbe` -> **25 passed, 0 failed**; `wasm_kernel.nox` -> `crc=1936478463` | **VERIFIED** |
| **Freestanding (`--profile freestanding`)** | **60 pure modules** (`core/*`, `transforms/*`, `filters/*`, `composite/*`, `draw/*`, `animation/*`, `pipeline/{nodes,graph,planner,tiles,cache,executor,gpu_adapter}`, `codecs/{deflate,sniff,registry,gif,*_adapter}`, `cli/options.nox`, `adapters/aura.nox`, `examples/wasm_kernel.nox`) | Excluded (requires OS FS/HTTP/OS argv) | `noxc check --profile freestanding` -> **0 type errors across all 60 modules** | **VERIFIED** |
| **WASM (`--target wasm32-wasi`)** | Pure kernel + WASI-backed `nox.test` & `libm` | In-memory & WASI VFS; no native C dynamic codecs | `noxc build --target wasm32-wasi` + `wasmtime 51.0.0`: `examples/wasm_kernel.nox` -> `wasm-kernel-ok 8x8 crc=1936478463` (bit-exact with LLVM/QBE); `tests/platforms/portability_test.nox` -> `portability_test-ok` | **VERIFIED** |
| **WASM (`--target wasm32-freestanding`)** | Core pixel/buffer/limit subset (`core/image.nox` builds to **36 KiB** standalone `.wasm`) | Excluded | `core/image.nox` builds cleanly (`36K`); modules calling `nox.mathx.pow` (`core/color.nox` via `transforms/resize.nox`) fail at `wasm-ld` (`undefined symbol: pow`) because `wasm32-freestanding` omits WASI `libm` | **VERIFIED (SUBSET)** |
| **iOS (`--target ios-arm64`, `ios-simulator-arm64`)** | Pure-NOX kernel (`examples/wasm_kernel.nox`) | Static/object embeddable; no dynamic C codec shim | `noxc build --target ios-arm64 --emit-obj` -> `Mach-O 64-bit object arm64` (**427 KiB**); `ios-simulator-arm64` -> `Mach-O 64-bit object arm64` (**383 KiB**) | **VERIFIED (CROSS-COMPILE)** |
| **Android (`--target android-arm64`)** | Pure-NOX kernel (`examples/wasm_kernel.nox`) | Static/object embeddable; no dynamic C codec shim | `noxc build --target android-arm64 --emit-obj` -> `ELF 64-bit LSB relocatable, ARM aarch64` (**501 KiB**) | **VERIFIED (CROSS-COMPILE)** |
| **macOS x64** | Configured in GitHub Actions | Configured in GitHub Actions | Not executed locally on x86_64 macOS hardware | **CI CONFIGURED (NOT VERIFIED LOCALLY)** |
| **Linux x64 / arm64** | Configured in GitHub Actions (`.github/workflows/ci.yml`) | Configured in GitHub Actions | Not executed locally on Linux | **CI CONFIGURED (NOT VERIFIED LOCALLY)** |
| **Windows x64** | Configured in GitHub Actions (LLVM backend) | Configured in GitHub Actions | Not executed locally on Windows (`QBE` skipped on Windows in CI) | **CI CONFIGURED (NOT VERIFIED LOCALLY)** |

---

## 2. `ResourceLimits.constrained_wasm()` Profile

For memory-constrained WASM and embedded environments, Prism provides `ResourceLimits.constrained_wasm()` in [`core/limits.nox`](../core/limits.nox):

| Limit | Value | Purpose |
|---|---:|---|
| `max_width` / `max_height` | `4,096` px | Bounds per-axis raster allocations |
| `max_pixels` | `16,777,216` (16 MP) | Prevents pixel-count decompression bombs |
| `max_decoded_bytes` | `33,554,432` (32 MiB) | Fits safely inside default 32-bit WASM linear memory |
| `max_input_bytes` | `8,388,608` (8 MiB) | Caps encoded input container size |
| `max_frames` | `24` | Caps multi-frame GIF/animation decoding |
| `max_metadata_bytes` | `262,144` (256 KiB) | Bounds EXIF/ICC metadata buffers |
| `max_chunk_bytes` | `4,194,304` (4 MiB) | Caps container chunk allocation |
| `max_temp_bytes` | `0` | Disables disk spill in sandboxed/WASM runtimes |
| `max_work_ms` | `5,000` ms | Host execution deadline |

---

## 3. Freestanding & WASM Usage Guidelines

1. **Import submodules directly rather than `prism.nox`:** The top-level [`prism.nox`](../prism.nox) facade re-exports hosted file, CLI, HTTP, and parallel `spawn` modules (`adapters/file.nox`, `adapters/http.nox`, `cli/commands.nox`, `pipeline/streaming.nox`, `pipeline/parallel.nox`). Freestanding and `wasm32-*` consumers should import directly from the 55 pure submodules (as demonstrated in [`examples/wasm_kernel.nox`](../examples/wasm_kernel.nox)).
2. **Use `wasm32-wasi` when color/resampling math uses `pow`:** `core/color.nox` (sRGB ↔ linear gamma) calls `nox.mathx.pow`, which links against WASI `libm` on `wasm32-wasi`. `wasm32-freestanding` has no `libm` and should only be used with core buffer/pixel/integer modules (`core/image.nox`, `core/pixel.nox`, `core/limits.nox`, `core/storage.nox`).
3. **Optional Native Codecs (`JPEG`, `WebP`, `TIFF`):** On all targets where the optional C ABI shim is not linked (including `wasm32-wasi`, `wasm32-freestanding`, and `--profile freestanding`), `is_native_*_available()` returns `False`, pure-NOX header probers (`probe_jpeg`, `probe_webp`, `probe_tiff`) remain available, and `decode_*` / `encode_*` deterministically raise `CodecUnavailableError`.
