# Prism Performance Report (`v1.4.0`)

> **Measured Date:** 2026-12-02  
> **Host Hardware & OS:** macOS arm64 (Apple Silicon)  
> **Compiler:** `noxc 2.2.145` (`/Users/melihburakmemis/.nox-lang/bin/noxc`)  
> **Benchmark Script:** [`benchmarks/scripts/run_benchmarks.nox`](../benchmarks/scripts/run_benchmarks.nox)  
> **Machine-Readable Baseline:** [`benchmarks/perf_baseline.json`](../benchmarks/perf_baseline.json)

Per `AGENTS.md` §3.12, Prism makes **no unmeasured cross-library performance claims** (e.g., against C-backed libvips/Sharp or Pillow). All metrics below are real wall-clock measurements taken directly on this host using `nox.time.monotonic_ns()` after 2 warmup iterations per scenario.

---

## 1. Measured Micro-Benchmarks (`v1.4.0` LLVM vs. QBE)

| Scenario | Workload | Iters | LLVM p50 (us) | LLVM mean (us) | LLVM ops/s | QBE p50 (us) | QBE mean (us) | QBE ops/s |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| `ppm_encode_128x128` | 128×128 RGBA8 -> P6 PPM | 8 | 931 | 930 | 1,074 | 1,347 | 1,283 | 742 |
| `ppm_decode_128x128` | P6 PPM -> 128×128 RGBA8 | 8 | 243 | 241 | 4,115 | 362 | 377 | 2,762 |
| `png_encode_128x128` | 128×128 RGBA8 -> PNG (pure NOX Zlib) | 5 | 2,715 | 2,708 | 368 | 4,084 | 4,162 | 244 |
| `png_decode_128x128` | PNG -> 128×128 RGBA8 (pure NOX inflate) | 5 | 5,463 | 5,423 | 183 | 7,410 | 7,353 | 134 |
| `gif_encode_128x128` | 128×128 RGBA8 -> GIF89a (LZW) | 5 | 1,821 | 1,822 | 549 | 2,577 | 2,574 | 388 |
| `gif_decode_128x128` | GIF89a -> 128×128 RGBA8 (LZW) | 5 | 3,390 | 3,491 | 294 | 4,744 | 4,807 | 210 |
| `resize_bilinear_128_to_64` | 128×128 -> 64×64 Bilinear (alpha-safe) | 5 | 1,427 | 1,417 | 700 | 1,807 | 1,908 | 553 |
| `resize_lanczos3_128_to_64` | 128×128 -> 64×64 Lanczos-3 (alpha-safe) | 5 | 10,708 | 10,658 | 93 | 15,345 | 15,335 | 65 |
| `gaussian_blur_128x128_r2` | 128×128 Separable Gaussian (`r=2, sigma=1.5`) | 5 | 5,499 | 5,525 | 181 | 8,134 | 8,285 | 122 |
| `composite_layers_128x128_4layers` | 128×128 canvas + 4×(64×64) blend layers | 5 | 12,232 | 12,167 | 81 | 17,761 | 17,889 | 56 |
| `batch_8x64x64_process` | Parallel `spawn` batch: 8×(64×64) crop+brightness | 5 | 14,295 | 14,270 | 69 | 22,549 | 22,870 | 44 |

---

## 2. Measured Speedup vs. `v0.9.9` Baseline (`Span` Hot-Loop Optimization)

Phase F20 (`v1.4.0`) introduced `PixelStorage.row_span(y)`, hoisted format dispatch in `PixelStorage.fill_all`, and direct `Span` row access in `filters/gaussian.nox` and `filters/convolution.nox`:

| Scenario | `v0.9.9` LLVM p50 (us) | `v1.4.0` LLVM p50 (us) | LLVM Speedup | `v0.9.9` QBE p50 (us) | `v1.4.0` QBE p50 (us) | QBE Speedup |
|---|---:|---:|---:|---:|---:|---:|
| `gaussian_blur_128x128_r2` | 17,755 | 5,499 | **3.23×** | 19,015 | 8,134 | **2.34×** |
| `ppm_encode_128x128` | 1,270 | 931 | **1.36×** | 1,367 | 1,347 | **1.01×** |
| `resize_bilinear_128_to_64` | 2,109 | 1,427 | **1.48×** | 2,270 | 1,807 | **1.26×** |

---

## 3. Reproducing Locally

```bash
noxc run benchmarks/scripts/run_benchmarks.nox
noxc run --backend qbe benchmarks/scripts/run_benchmarks.nox
```
