# Prism Performance Report (`v2.1.0`)

> **Measured Date:** 2026-12-08  
> **Host Hardware & OS:** macOS arm64 (Apple Silicon)  
> **Compiler:** `noxc 2.2.162` (`/Users/melihburakmemis/.nox-lang/bin/noxc`)  
> **Benchmark Script:** [`benchmarks/scripts/run_benchmarks.nox`](../benchmarks/scripts/run_benchmarks.nox)  
> **Machine-Readable Baseline:** [`benchmarks/perf_baseline.json`](../benchmarks/perf_baseline.json)

Per `AGENTS.md` §3.12, Prism makes **no unmeasured cross-library performance claims**. All metrics below are real uncontended wall-clock measurements taken directly on this host using `nox.time.monotonic_ns()` after 2 warmup iterations per scenario.

---

## 1. Measured Micro-Benchmarks (`v2.1.0` LLVM vs. QBE)

| Scenario | Workload | Iters | LLVM p50 (us) | LLVM mean (us) | LLVM ops/s | QBE p50 (us) | QBE mean (us) | QBE ops/s |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| `ppm_encode_128x128` | 128×128 RGBA8 -> P6 PPM | 8 | 1,109 | 1,100 | 901 | 1,760 | 1,710 | 568 |
| `ppm_decode_128x128` | P6 PPM -> 128×128 RGBA8 | 8 | 276 | 269 | 3,623 | 453 | 447 | 2,207 |
| `png_encode_128x128` | 128×128 RGBA8 -> PNG (pure NOX Zlib) | 5 | 2,328 | 2,356 | 429 | 3,431 | 3,477 | 291 |
| `png_decode_128x128` | PNG -> 128×128 RGBA8 (pure NOX inflate) | 5 | 4,637 | 4,624 | 215 | 6,173 | 6,234 | 161 |
| `gif_encode_128x128` | 128×128 RGBA8 -> GIF89a (LZW) | 5 | 1,643 | 1,657 | 608 | 2,263 | 2,261 | 441 |
| `gif_decode_128x128` | GIF89a -> 128×128 RGBA8 (LZW) | 5 | 3,121 | 3,112 | 320 | 4,085 | 4,100 | 244 |
| `resize_bilinear_128_to_64` | 128×128 -> 64×64 Bilinear (separable, alpha-safe) | 5 | 515 | 520 | 1,941 | 720 | 721 | 1,388 |
| `resize_lanczos3_128_to_64` | 128×128 -> 64×64 Lanczos-3 (separable, alpha-safe) | 5 | 1,162 | 1,165 | 860 | 1,576 | 1,581 | 634 |
| `gaussian_blur_128x128_r2` | 128×128 Separable Gaussian (`r=2, sigma=1.5`) | 5 | 4,967 | 4,950 | 201 | 6,914 | 6,908 | 144 |
| `composite_layers_128x128_4layers` | 128×128 canvas + 4×(64×64) blend layers | 5 | 1,303 | 1,310 | 767 | 1,852 | 1,855 | 539 |
| `batch_8x64x64_process` | Parallel `spawn` batch: 8×(64×64) crop+brightness | 5 | 8,778 | 8,758 | 113 | 11,786 | 11,782 | 84 |

---

## 2. Measured Cumulative Speedup vs. `v0.9.9` Baseline (`v2.1.0` Optimization Pass)

`v2.1.0` added 256-entry `SRGB_TO_LINEAR_LUT`, `Span` `crop`/`convert_format`/`enhance`/`_copy_tile_interior`, 2-pass separable resampling with precomputed weights (`transforms/resize.nox`), single-buffer in-place `composite_layers` (`composite/layers.nox`), and 256-LUT CRC-32 / NMAX=5552 Adler-32 / 9-bit Huffman DEFLATE (`codecs/deflate.nox`):

| Scenario | `v0.9.9` LLVM p50 | `v1.4.0` LLVM p50 | `v2.1.0` LLVM p50 | `v2.1.0` vs `v0.9.9` (LLVM) | `v0.9.9` QBE p50 | `v2.1.0` QBE p50 | `v2.1.0` vs `v0.9.9` (QBE) |
|---|---:|---:|---:|---:|---:|---:|---:|
| `composite_layers_128x128_4layers` | 19,586 us | 12,232 us | **1,303 us** | **15.03×** | 20,573 us | **1,852 us** | **11.11×** |
| `resize_lanczos3_128_to_64` | 15,453 us | 10,708 us | **1,162 us** | **13.30×** | 17,205 us | **1,576 us** | **10.92×** |
| `resize_bilinear_128_to_64` | 2,109 us | 1,427 us | **515 us** | **4.10×** | 2,270 us | **720 us** | **3.15×** |
| `gaussian_blur_128x128_r2` | 17,755 us | 5,499 us | **4,967 us** | **3.57×** | 19,015 us | **6,914 us** | **2.75×** |
| `batch_8x64x64_process` | 21,941 us | 14,295 us | **8,778 us** | **2.50×** | 26,668 us | **11,786 us** | **2.26×** |
| `gif_decode_128x128` | 5,666 us | 3,390 us | **3,121 us** | **1.82×** | 5,711 us | **4,085 us** | **1.40×** |
| `png_decode_128x128` | 7,550 us | 5,463 us | **4,637 us** | **1.63×** | 8,170 us | **6,173 us** | **1.32×** |
| `png_encode_128x128` | 3,369 us | 2,715 us | **2,328 us** | **1.45×** | 4,096 us | **3,431 us** | **1.19×** |

---

## 3. Reproducing Locally

```bash
noxc run benchmarks/scripts/run_benchmarks.nox
noxc run --backend qbe benchmarks/scripts/run_benchmarks.nox
```
