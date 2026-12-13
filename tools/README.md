# PBLang Self-Hosted Compiler & Pure-PBLang CLI Toolchain (`tools/`)

This directory contains **`61` 100% Pure-PBLang (`.sapp`)** compiler drivers, **`PB-NooGraph v6.3.0`** 8-Silicon E-Graph / Binary Size Budget Planner / Full Multi-Resource Telemetry Auditor / SIMD-THP Planner / All-10-Backend Router / Deforestation / Cross-OS Resources / Anti-TOCTOU / CWE-Hardening CLI tools, `PBMathlib 405+` Lean-4.36-class automated theorem provers, smart isolated test runners, reuse/dependency auditors, developer workflows, diagnostic/lint/benchmark/design/performance tools, security & OPSEC privacy auditors, universal cross-device release bundlers, and emulated release verifiers for **PBLang `6.3.0`** — with **zero Python or Node.js scripts**.

All pure-PBLang tools support clean `NO_COLOR` / `COLUMNS`-responsive TUI output and pass strict static/security verification.

---

## Flagship Pure-PBLang CLI Tools (`6.3.0`)

| File | Description |
| :--- | :--- |
| [pbnoograph.sapp](pbnoograph.sapp) | **`PB-NooGraph v6.3.0`** Post-LLVM Compiler, Binary Size Budget Planner, Full Multi-Resource Telemetry Auditor, SIMD/THP Planner, All-10-Backend Router, Deforestation, Cross-OS Resource Governor & Anti-TOCTOU/CWE Security CLI powered by the 0-import `stdlib/compiler/pb_noograph_core.sapp` & `stdlib/compiler/pb_noograph_security_fabric.sapp` engines — runs `demo [--json]`, `size-audit [--json]` (live Stage-4 ELF measurements + 8-silicon monotonic zero-bloat size budget matrix), `telemetry [--json]` (live OS `/proc`/thermal/energy multi-resource `min/med/avg/max` audit, `wx_strict: true`, `rwx_pages: 0`), `simd-plan [--profile <8 profiles>] [--json]` (THP `>= 2 MiB`, unroll & composable Stage-4 SIMD kernels), `backends [--json]` (ranks all 10 `PBLang` backends with strict `W^X`, `rwx_pages: 0`, `frozen: true`), `optimize [--profile x64_avx2_peak\|x64_eco_6w\|arm64_neon\|riscv64_rvv\|wasm32_simd\|dos16_8086\|retro8_z80_6502\|mcu_size] [--json]`, `fuse [--n 200000] [--json]` (`0 B` intermediate alloc + live static 0-libc Stage-4 ELF execution & parity), `fabric [--json]` (atomic epoch router + strict `W^X` `0` RWX pages), `resources [--os linux\|windows\|macos\|android\|ios\|wasi\|bare_metal\|entelechon_os] [--profile <prof>] [--json]` (Cross-OS multi-resource CPU/RAM/Storage/Energy governor), `audit-toctou [--json]` (All 5 Anti-TOCTOU adversarial laws), `audit-cwe [--json]` (6-Class non-TOCTOU CWE hardening audit: `CWE-208`/`226`/`190`/`20`/`787`/`693`), `proof-carry [--json]` (PBMathlib proof-carrying IR verification), and `bench [--json]` (all 8 silicon profiles). |
| [pbprove.sapp](pbprove.sapp) | `PBMathlib 405+` Lean-4.36-Class Automated Theorem Prover & Proof-Carrying IR CLI powered by the 0-import `stdlib/math/sovereign_lean_auto_tactics.sapp` engine & `stdlib/math/lean_cic_prover.sapp` — runs `verify_size` (`tac_verify_size_monotonic` zero-bloat & flash/RAM budget certificate), `verify_bitop` (`tac_verify_bitop_bounds` 8/16/32/64-bit hardware BitOps bounds), `verify_csr` (`tac_verify_csr_bounds` CWE-125-free CSR SpMV bounds), `verify_unroll` (`tac_verify_unroll_equiv` Euclidean loop-unroll equivalence `2 <= f <= 16`), `verify_simd_bounds` (`tac_verify_simd_lane_bounds` CWE-125-free SIMD vector load bounds `1 <= w <= 64`), `abbrev_ring` (`tac_abbrev_ring` token-safe algebraic abbreviation expansion + `tac_ring`), `polyrith`, `decide_range`, `verify_monotonic`, `push_neg`, `linear_combination`, `proof_carry` (`bounds`/`disjoint`/`rewrite`), `positivity`, `gcongr`, `aesop` / `aesop_lite`, `contrapose`, `exfalso`, `congr`, `calc`, `by_cases`, `induct`, `grind`/`#grind_lint`, `ring`, `field_simp`, `omega`, `linarith` (Farkas certificates), `nlinarith` (SOS), `simp`/`simp?`, `norm_num` (`bigint`), `tauto`, `decide`, `verify_termination`, `verify_algebraic_laws`, combined `mathlib --json` (`405` verified CIC + auto theorems, `0 sorry`), and `bench --json`. |
| [pbtest_isolated.sapp](pbtest_isolated.sapp) | Universal Smart & Isolated Test Runner CLI powered by the 0-import `stdlib/testing/sovereign_isolated_test_runner.sapp` engine — runs ANY project's `.sapp` tests with least-privilege auto-sandbox classification (`sandbox_pure` -> `--sandbox`, `sandbox_stdlib`, `sandbox_fs`, `sandbox_fs_exec`, `allow_all`, `// @test-caps:` overrides), headless `DISPLAY`/`XAUTHORITY`/`WAYLAND_DISPLAY` unset isolation, auto-cleaned per-test `TMPDIR`, `--changed` git filtering, `--workers N` parallelism, `--timeout <sec>`, `--strict-sandbox`, `--json`, and post-run workspace hygiene checks. |
| [pbreuse_audit.sapp](pbreuse_audit.sapp) | Pure-PBLang static import DAG & decoupled reuse auditor verifying zero circular imports, zero fragile `"stdlib/..."` or `"../..."` paths, zero dynamic stdlib imports, and zero broken `stdlib:` references in `CHEATSHEET.md` (`--json --strict`). |
| [pbc.sapp](pbc.sapp) | Self-hosted PBLang compiler driver supporting `.pbck` v1 bytecode (`--target pbck`), hosted `C99` (`--target c`), Stage-4 `v6.3.0` Compact x86-64 Encoding (`mov32`/`disp8`/`.rodata` string-pool dedup/shared `__pb_s4_mmap_thp`, `0` RWX strict `W^X`), Inline Hardware BitOps (`s4_i64_ctz`, `s4_i64_clz`, cached-fast `s4_i64_popcnt`), Universal `4×` Counted-Loop Unroller, Direct XMM Ops, 8-Wide Floyd-Warshall & 3 New Composable 0-Libc AVX2+FMA Primitives (`s4_f64_fill_mod_affine`, `s4_f64_spmv_csr`, `s4_bytes_find_sub`, plus THP `MADV_HUGEPAGE >= 2 MiB`, `s4_bytes_count_transitions`, `s4_bytes_hamming_u8`, `s4_f64_rot2_strided`, `s4_i64_floyd_allpairs`, `s4_f64_map_fma`, `s4_f64_quad_hits`, `s4_f64_cnd_vec`, Cached-CPUID, 1-Insn GPR/ARX & Direct XMM Accumulate, Branchless FP64 Select, 128 B/iter 4× `s4_bytes_find_u8`, `s4_i64_min_add_row`, `s4_f64_rot2`, `s4_f64_fir_conv`, `s4_bytes_adler32`, Multi-Statement Leaf Auto-Inlining, Local Constant Propagation, FP64 Constant Folding/LICM, `s4_bytes_sobel3x3`, `s4_f64_layernorm_relu`, `s4_i64_groupby_sum`, `s4_i64_radix_sort32`, Granlund-Montgomery Magic-Div, Hardware 32-bit `rol`/`ror`, SIB `disp8`, `min3`/`max3` `CMOV`, `s4_bytes_fill/fill_linear/fill_lut4/crc32_ieee/crc32c`, `s4_f64_stencil5/fft_stage`, `s4_nproc`, `s4_parallel_gemm`, `s4_parallel_for`, `s4_f64_dot/sum/axpy/gemm/transpose/matvec`, `s4_bytes_count/xor`), 8–9 GPR Allocator, TCO & Leaf XMM-Pinned (`xmm8..xmm15`) static Linux `x86-64 ELF64` (`--target x64`), dynamic OS-FFI `ELF64` (`--target x64-dyn`), Windows `PE32+` `.exe` (`--target pe64`), `ARM64 ELF64` (`--target arm64`), `RISC-V 64` (`rv64`), `WASM32` (`--target wasm`), and `<= 32-bit` targets (`--target x86`, `pe32`, `rv32`, `dos16`, `cpm80`, `c64`, `avr8`). |
| [pbdoctor.sapp](pbdoctor.sapp) | Pure-PBLang runtime, hardware, CPU/SIMD, multi-core `PBLANG_WORKERS`, OS/BSD, and toolchain diagnostics (`pblang doctor --json`). |
| [pblint.sapp](pblint.sapp) | Strict Pure-PBLang static linter with Levenshtein identifier hints, unused/pitfall checks, non-blocking SSOT duplication advisor (`--strict-ssot`, `--no-ssot`), and security hygiene rules (`pblang lint <file.sapp>`). |
| [pbflow.sapp](pbflow.sapp) | Human-first developer flow CLI (`guide`, `test` [delegates to smart isolated test runner], `new <cli\|web\|ai\|data\|script\|test\|lab_audit> <name>`, `override-demo`, `explain <file.sapp>`, `privacy <file.sapp>`, `doctor`). |
| [pbdesign.sapp](pbdesign.sapp) | Sovereign Visual Design System CLI (`themes`, `preview <theme> --mode tui\|html\|drawlist`, `contrast`, `layout` — 10 WCAG 2.1 AAA themes). |
| [pbperf.sapp](pbperf.sapp) | Hardware-near-peak SIMD `f64buf_*` / `hpc_gemm`, BitNet b1.58 `mul=0`, SHA-256, and VM speed profiler & execution backend advisor (`bench --quick`). |
| [pbbench.sapp](pbbench.sapp) | Pure-PBLang micro-benchmark runner reporting `min`, `avg`, `median`, `p95`, and `ops/sec` (`--self` or custom `.sapp` targets). |
| [build_universal_devices.sapp](build_universal_devices.sapp) | 100% Pure-PBLang universal device cross-bundler producing all `36` standalone executables & Apache-2.0 (`LICENSE`/`NOTICE`) packages across 64-bit, BSD, 32-bit, 16-bit, 8-bit, MCU, mobile, and WASI targets, plus `SHA256SUMS.txt` and `CycloneDX 1.5` SBOM. |
| [verify_universal_release_emulated.sapp](verify_universal_release_emulated.sapp) | Built-in Pure-PBLang emulated universal release verifier validating every generated cross-platform binary/package (`23/23` checks). |
| [ci_docs_privacy_audit.sapp](ci_docs_privacy_audit.sapp) | Pure-PBLang manifest version synchronizer, `pblang.lock` host-path check, relative Markdown link checker (`11` doc indexes), and public zero-OPSEC leak gate across all tracked files. |
| [ci_source_validation.sapp](ci_source_validation.sapp) | Pure-PBLang source validation gate for CI workflows (syntax, static checks, and hygiene). |
| [vm_lab_hosted_report.sapp](vm_lab_hosted_report.sapp) | 100% Pure-PBLang content-bound SHA-256 hosted VM lab evidence recorder, verifier, and multi-lane rollup generator (`record`, `verify`, `rollup`). |
| [pbsecure.sapp](pbsecure.sapp) | Interprocedural static taint, sink, SQLi/XSS, and capability policy analyzer. |
| [pbaudit.sapp](pbaudit.sapp) | Atomic resumable per-module repository security & quality auditor. |
| [pblock.sapp](pblock.sapp) | Portable relative `pblang.lock` (`pblang-package-tree-v2`) validator, Ed25519 manifest binder, and publisher. |
| [pblang_stage3_selfhost_driver.sapp](pblang_stage3_selfhost_driver.sapp) | Unified CLI driver for Stage-3 runtime checks, 6 Hardware Emulators (`emulators`), and 8-Target Bus Manager (`discover`). |
| [pbcheck.sapp](pbcheck.sapp) | Pure-PBLang static checker CLI driver (`check`, contract & `@nogc` verification). |
| [pbbuild.sapp](pbbuild.sapp) | Pure-PBLang build orchestration & packaging frontend. |
| [pbdebug.sapp](pbdebug.sapp) | Pure-PBLang interactive / DAP time-travel debugger frontend. |
| [pbanalyze.sapp](pbanalyze.sapp) | Pure-PBLang AST, call-graph, and symbol complexity analyzer (`pbcodegraph.sapp`, `pbgraph.sapp`). |
| [strict_inventory_scan.sapp](strict_inventory_scan.sapp) | Strict inventory & graph-manifest compliance scanner (`supervised_strict_inventory_scan.sapp`, `strict_scan_graph_manifest.sapp`). |

---

## Quick Verification

```bash
# Run PB-NooGraph v6.3.0 size-audit/telemetry/simd-plan/backends/demo/resources/CWE/anti-TOCTOU audits, PBMathlib 405+ prover, isolated smart tests, reuse audit, diagnostics & privacy audit
pblang run --allow-all tools/pbnoograph.sapp -- demo --json
pblang run --allow-all tools/pbnoograph.sapp -- size-audit --json
pblang run --allow-all tools/pbnoograph.sapp -- telemetry --json
pblang run --allow-all tools/pbnoograph.sapp -- simd-plan --json
pblang run --allow-all tools/pbnoograph.sapp -- backends --json
pblang run --allow-all tools/pbnoograph.sapp -- resources --json
pblang run --allow-all tools/pbnoograph.sapp -- audit-cwe --json
pblang run --allow-all tools/pbnoograph.sapp -- audit-toctou --json
pblang run tools/pbprove.sapp -- mathlib --json
pblang run tools/pbtest_isolated.sapp --allow-all -- --workers 4 --json
pblang run tools/pbreuse_audit.sapp --allow-all -- --json --strict
pblang doctor --json
pblang run tools/ci_docs_privacy_audit.sapp --allow-all -- --expected-version 6.3.0
```
