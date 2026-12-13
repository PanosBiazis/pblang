# PBLang Self-Hosted Compiler & Pure-PBLang CLI Toolchain (`tools/`)

This directory contains **`61` 100% Pure-PBLang (`.sapp`)** compiler drivers, **`PB-NooGraph v6.5.0`** 8-Silicon E-Graph / Total-Sweep Planner & Certifier / Work-Stealing Parallel & SIMD Planner / 5-Axis Dominance Gate / Binary Size Budget Planner / Full Multi-Resource Telemetry Auditor / All-10-Backend Router / Deforestation / Cross-OS Resources / Anti-TOCTOU / CWE-Hardening CLI tools, Landmark `PBMathlib 507/507` Lean-4.36-class automated theorem provers, smart isolated test runners, reuse/dependency auditors, developer workflows, diagnostic/lint/benchmark/design/performance tools, security & OPSEC privacy auditors, universal cross-device release bundlers, and emulated release verifiers for **PBLang `6.5.0`** — with **zero Python or Node.js scripts**.

All pure-PBLang tools support clean `NO_COLOR` / `COLUMNS`-responsive TUI output and pass strict static/security verification.

---

## Flagship Pure-PBLang CLI Tools (`6.5.0`)

| File | Description |
| :--- | :--- |
| [pbnoograph.sapp](pbnoograph.sapp) | **`PB-NooGraph v6.5.0`** Post-LLVM Compiler, Total-Sweep Pass Planner, Aggregate Total-Sweep Supremacy Certifier, Work-Stealing Parallel & SIMD Planner, 5-Axis Zero-Loss Dominance Gate, Binary Size Budget Planner, Full Multi-Resource Telemetry Auditor, All-10-Backend Router, Deforestation, Cross-OS Resource Governor & Anti-TOCTOU/CWE Security CLI powered by the 0-import `stdlib/compiler/pb_noograph_core.sapp` & `stdlib/compiler/pb_noograph_security_fabric.sapp` engines — runs `demo [--json]`, `sweep-plan [--profile <8 profiles>] [--json]` (GPR pinning budgets `5`/`8`/`4`/`2`, BMI1/LZCNT, Harley-Seal CSA `>= 256 B`, bounded `2..128 MiB` THP, 8-way prefetch, universal loop inversion & all 6 new v6.5 primitives), `certify-sweep [--json]` (aggregate Total-Sweep wall/RSS/binary certification with strict `W^X` `all_zero_rwx: true`, `rwx_pages: 0`, `frozen: true`), `parallel-plan [--profile <8 profiles>] [--cores N] [--json]`, `dominance [--json]` (5-axis `wall_ms`/`rss_kb`/`minor_faults`/`binary_bytes`/`energy_mj` zero-loss dominance gate, `wx_strict: true`, `rwx_pages: 0`, `frozen: true`), `size-audit [--json]` (live Stage-4 ELF measurements + 8-silicon monotonic zero-bloat size budget matrix), `telemetry [--json]` (live OS `/proc`/thermal/energy multi-resource `min/med/avg/max` audit, `wx_strict: true`, `rwx_pages: 0`), `simd-plan [--profile <8 profiles>] [--json]`, `backends [--json]` (ranks all 10 `PBLang` backends with strict `W^X`, `rwx_pages: 0`, `frozen: true`), `optimize [--profile x64_avx2_peak\|x64_eco_6w\|arm64_neon\|riscv64_rvv\|wasm32_simd\|dos16_8086\|retro8_z80_6502\|mcu_size] [--json]`, `fuse [--n 200000] [--json]`, `fabric [--json]`, `resources [--os linux\|windows\|macos\|android\|ios\|wasi\|bare_metal\|entelechon_os] [--profile <prof>] [--json]`, `audit-toctou [--json]` (All 5 Anti-TOCTOU adversarial laws), `audit-cwe [--json]` (6-Class non-TOCTOU CWE hardening audit: `CWE-208`/`226`/`190`/`20`/`787`/`693`), `proof-carry [--json]`, and `bench [--json]` (all 8 silicon profiles). |
| [pbprove.sapp](pbprove.sapp) | Landmark **`PBMathlib 507/507`** Lean-4.36-Class Automated Theorem Prover & Proof-Carrying IR CLI powered by the 0-import `stdlib/math/sovereign_lean_auto_tactics.sapp` engine & `stdlib/math/lean_cic_prover.sapp` — runs `verify_base64` (`tac_verify_base64_len` RFC-4648 exact output length & CWE-787 buffer-safety cert), `verify_cosine` (`tac_verify_cosine_cauchy` Cauchy-Schwarz unit-interval `dot^2 <= na*nb` concrete `omega` & 2D/3D symbolic SOS `nlinarith`), `verify_harley_seal` (`tac_verify_harley_seal_popcnt` AVX2 Harley-Seal 256B CSA block+tail & CWE-125-free bit-count cert), `verify_myers`, `verify_worksteal`, `verify_softmax`, `verify_size`, `verify_bitop`, `verify_csr`, `verify_unroll`, `verify_simd_bounds`, `abbrev_ring`, `polyrith`, `decide_range`, `verify_monotonic`, `push_neg`, `linear_combination`, `proof_carry` (`bounds`/`disjoint`/`rewrite`), `positivity`, `gcongr`, `aesop` / `aesop_lite`, `contrapose`, `exfalso`, `congr`, `calc`, `by_cases`, `induct`, `grind`/`#grind_lint`, `ring`, `field_simp`, `omega`, `linarith` (Farkas certificates), `nlinarith` (SOS), `simp`/`simp?`, `norm_num` (`bigint`), `tauto`, `decide`, `verify_termination`, `verify_algebraic_laws`, combined `mathlib --json` (**`507` verified CIC + auto theorems, `0 sorry`**), and `bench --json`. |
| [pbtest_isolated.sapp](pbtest_isolated.sapp) | Universal Smart & Isolated Test Runner CLI powered by the 0-import `stdlib/testing/sovereign_isolated_test_runner.sapp` engine — runs ANY project's `.sapp` tests with least-privilege auto-sandbox classification (`sandbox_pure` -> `--sandbox`, `sandbox_stdlib`, `sandbox_fs`, `sandbox_fs_exec`, `allow_all`, `// @test-caps:` overrides), headless `DISPLAY`/`XAUTHORITY`/`WAYLAND_DISPLAY` unset isolation, auto-cleaned per-test `TMPDIR`, `--changed` git filtering, `--workers N` parallelism, `--timeout <sec>`, `--strict-sandbox`, `--json`, and post-run workspace hygiene checks. |
| [pbreuse_audit.sapp](pbreuse_audit.sapp) | Pure-PBLang static import DAG & decoupled reuse auditor verifying zero circular imports, zero fragile `"stdlib/..."` or `"../..."` paths, zero dynamic stdlib imports, and zero broken `stdlib:` references in `CHEATSHEET.md` (`--json --strict`). |
| [pbc.sapp](pbc.sapp) | Self-hosted PBLang compiler driver supporting `.pbck` v1 bytecode (`--target pbck`), hosted `C99` (`--target c`), Stage-4 `v6.5.0` Total-Sweep x86-64 (cached BMI1/LZCNT + AVX-512VL/AVX2 affine bitops, 5/10-GPR leaf pinning, 8-way prefetch `bsearch_batch` & `bloom_probe_batch`, 32px `boxblur3x3`, 128B `find_sub`, AVX-512VL/Harley-Seal CSA `bytes_popcnt`, and 6 new composable 0-libc primitives `s4_i64_fill_mod_affine`, `s4_f64_mandelbrot_row`, `s4_bytes_base64_enc`, `s4_f64_gelu_vec`, `s4_i64_merge_sorted`, `s4_f64_cosine_sim`; `0` `RWE` strict `W^X`) static Linux `x86-64 ELF64` (`--target x64`), dynamic OS-FFI `ELF64` (`--target x64-dyn`), 2nd-Wave Windows `PE32+` `.exe` (`--target pe64`, in-place `[rbp+disp8]`, branchless `CMOV`, inverted loops, `NX_COMPAT=1`, `0 RWX`), `ARM64 ELF64` & macOS Apple Silicon Mach-O (`--target arm64`, `CSEL`/`CBZ`/`CBNZ`, inverted loops, `MADD`/`FMADD`/`LSL`, `0 RWX`), `RISC-V 64` (`rv64`), `WASM32` (`--target wasm`, `select`, `i64.rotl`, LICM, bottom-tested loops — `5.27×` vs V8 JS), and all 7 2nd-Wave `<= 32-bit` targets (`--target x86`, `pe32`, `rv32`, `dos16`, `cpm80`, `c64`, `avr8`: inverted loops & peepholes, `0 RWX`). |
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
# Run PB-NooGraph v6.5.0 sweep-plan/certify-sweep/parallel-plan/dominance/size-audit/telemetry/simd-plan/backends/demo/resources/CWE/anti-TOCTOU audits, Landmark PBMathlib 507/507 prover, isolated smart tests, reuse audit, diagnostics & privacy audit
pblang run --allow-all tools/pbnoograph.sapp -- demo --json
pblang run --allow-all tools/pbnoograph.sapp -- sweep-plan --json
pblang run --allow-all tools/pbnoograph.sapp -- certify-sweep --json
pblang run --allow-all tools/pbnoograph.sapp -- parallel-plan --json
pblang run --allow-all tools/pbnoograph.sapp -- dominance --json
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
pblang run tools/ci_docs_privacy_audit.sapp --allow-all -- --expected-version 6.5.0
```
