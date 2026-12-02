# Prism Benchmarks

Reproducible micro-benchmarks for Prism's pure-NOX image processing kernels, codecs, and parallel batch pipeline.

## Running

```bash
# LLVM backend (default)
noxc run benchmarks/scripts/run_benchmarks.nox

# QBE backend
noxc run --backend qbe benchmarks/scripts/run_benchmarks.nox
```

## Recorded Results

- Machine-readable baseline: [`perf_baseline.json`](perf_baseline.json)
- Detailed report & methodology: [`../docs/performance.md`](../docs/performance.md)
