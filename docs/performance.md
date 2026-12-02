# Prism Performance Report (`v0.9.9`)

> **Measured Date:** 2026-12-02  
> **Host Hardware & OS:** macOS arm64 (Apple Silicon)  
> **Compiler:** `noxc 2.2.145` (`/Users/melihburakmemis/.nox-lang/bin/noxc`)  
> **Benchmark Script:** [`benchmarks/scripts/run_benchmarks.nox`](../benchmarks/scripts/run_benchmarks.nox)  
> **Machine-Readable Baseline:** [`benchmarks/perf_baseline.json`](../benchmarks/perf_baseline.json)

Per `AGENTS.md` §3.12, Prism makes **no unmeasured cross-library performance claims** (e.g., against C-backed libvips/Sharp or Pillow). All metrics below are real wall-clock measurements taken directly on this host using `nox.time.monotonic_ns()` after 2 warmup iterations per scenario.

---

## 1. Measured Micro-Benchmarks (LLVM vs. QBE)

| Scenario | Workload | Iters | LLVM p50 (us) | LLVM mean (us) | LLVM ops/s | QBE p50 (us) | QBE mean (us) | QBE ops/s |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| `ppm_encode_128x128` | 128×128 RGBA8 -> P6 PPM | 8 | 1,270 | 1,293 | 787 | 1,367 | 1,379 | 731 |
| `ppm_decode_128x128` | P6 PPM -> 128×128 RGBA8 | 8 | 299 | 302 | 3,344 | 372 | 371 | 2,688 |
| `png_encode_128x128` | 128×128 RGBA8 -> PNG (pure NOX Zlib) | 5 | 3,369 | 3,320 | 296 | 4,096 | 4,204 | 244 |
| `png_decode_128x128` | PNG -> 128×128 RGBA8 (pure NOX inflate) | 5 | 7,550 | 7,354 | 132 | 8,170 | 8,198 | 122 |
| `gif_encode_128x128` | 128×128 RGBA8 -> GIF89a (LZW) | 5 | 2,659 | 2,666 | 376 | 2,746 | 2,743 | 364 |
| `gif_decode_128x128` | GIF89a -> 128×128 RGBA8 (LZW) | 5 | 5,666 | 5,714 | 176 | 5,711 | 5,724 | 175 |
| `resize_bilinear_128_to_64` | 128×128 -> 64×64 Bilinear (alpha-safe) | 5 | 2,109 | 2,114 | 474 | 2,270 | 2,362 | 440 |
| `resize_lanczos3_128_to_64` | 128×128 -> 64×64 Lanczos-3 (alpha-safe) | 5 | 15,453 | 15,459 | 64 | 17,205 | 17,229 | 58 |
| `gaussian_blur_128x128_r2` | 128×128 Separable Gaussian (`r=2, sigma=1.5`) | 5 | 17,755 | 17,717 | 56 | 19,015 | 18,933 | 52 |
| `composite_layers_128x128_4layers` | 128×128 canvas + 4×(64×64) blend layers | 5 | 19,586 | 19,492 | 51 | 20,573 | 20,693 | 48 |
| `batch_8x64x64_process` | Parallel `spawn` batch: 8×(64×64) crop+brightness | 5 | 21,941 | 22,039 | 45 | 26,668 | 27,235 | 37 |

---

## 2. Reproducing Locally

```bash
noxc run benchmarks/scripts/run_benchmarks.nox
noxc run --backend qbe benchmarks/scripts/run_benchmarks.nox
```
