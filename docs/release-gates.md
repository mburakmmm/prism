# Prism 1.0.0 Release Gates

> **Binding Contract:** [`AGENTS.md`](../AGENTS.md) §25–§26  
> **Workflows:** [`.github/workflows/ci.yml`](../.github/workflows/ci.yml), [`.github/workflows/release.yml`](../.github/workflows/release.yml)

Every Prism release (`v1.0.0` and `1.x` updates) must satisfy all gates below before tagging and publishing:

1. **Formatting & Static Type Safety:**
   - `noxc fmt` clean on all modified `.nox` files.
   - `noxc check prism.nox` and `noxc check cli/main.nox` pass with **0 type errors**.
   - `noxc check --strict-spawn-shared prism.nox` passes with **0 concurrency aliasing errors**.
2. **Freestanding & WASM Portability:**
   - All 55 pure modules pass `noxc check --profile freestanding` with zero OS/FS imports.
   - `wasm32-wasi` builds of `examples/wasm_kernel.nox` and `tests/platforms/portability_test.nox` execute cleanly in `wasmtime` with bit-exact parity against native LLVM/QBE.
   - `wasm32-freestanding` build of `core/image.nox` succeeds.
3. **Cross-Backend Test Matrix:**
   - `noxc test` (LLVM) passes **18/18 suites (0 failed)**.
   - `noxc test --backend qbe` (QBE) passes **18/18 suites (0 failed)**.
4. **Security & Fuzzing:**
   - `tests/fuzz/header_fuzz_test.nox` (10,000 header fuzz iterations) and `tests/security/security_suite_test.nox` (overflow, decompression/dimension bombs, cyclic EXIF IFD, SSRF, path traversal, 2,000 mutations) pass with zero unhandled panics.
5. **Examples & Benchmarks:**
   - All 12 `examples/*.nox` compile and run cleanly on `noxc`.
   - `benchmarks/scripts/run_benchmarks.nox` and `docs/performance.md` record real measured latencies without unverified cross-library claims.
6. **Pure-NOX Package Integrity & Publishing:**
   - `nox.json` keeps `"source": "nox"` and matching version.
   - `CHANGELOG.md`, `README.md`, `docs/capabilities.md`, `docs/roadmap.md`, and `todo.md` are updated and committed prior to `git tag -a vX.Y.Z`, `git push`, and `noxc publish`.
