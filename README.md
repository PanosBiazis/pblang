<div align="center">

<img src="assets/brand/icon.svg" width="96" height="96" alt="PBLang icon" />

# PBLang `6.4.0`

**Self-Hosting, Zero-Dependency Universal Programming Language (`.sapp`) — `PB-NooGraph Apex Supremacy — All OS & All Devices` Era**  
*One clean language from `8-bit` MCUs and bare-metal `Ring-0` OS kernels to Desktop, Mobile, Web, AI & Quantum (`Q0 → Q3`).*

[![Release](https://img.shields.io/badge/release-v6.4.0-0A84FF?style=for-the-badge)](https://github.com/PanosBiazis/pblang/releases/tag/v6.4.0)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache_2.0_%2B_NOTICE-2EA043?style=for-the-badge)](LICENSE)
[![Cheat Sheet](https://img.shields.io/badge/Cheat_Sheet-Humans_%26_LLMs-10B981?style=for-the-badge)](CHEATSHEET.md)
[![Benchmarks](https://img.shields.io/badge/Benchmarks-All_108_Workloads_%C3%97_17_Languages_(All_Resources)-F59E0B?style=for-the-badge)](docs/BENCHMARKS.md)
[![Targets](https://img.shields.io/badge/Targets-64%2F32%2F16%2F8--bit_%7C_BSD_%7C_Mobile_%7C_WASM_%7C_Ring--0-8A2BE2?style=for-the-badge)](#universal-target-matrix)
[![Security](https://img.shields.io/badge/Security-Anti--TOCTOU_%2B_6_CWE_%2B_TLS_1.3_%2B_ML--KEM--768-00C7B7?style=for-the-badge)](SECURITY.md)

[Quick Start](#quick-start) · [Open Benchmarks (108 Workloads × 17 Languages)](docs/BENCHMARKS.md) · [Cheat Sheet (Humans & LLMs)](CHEATSHEET.md) · [Decoupled Reuse Guide](docs/DECOUPLED_REUSE_AND_DEPENDENCY_GUIDE.md) · [Core Capabilities](#core-capabilities) · [Universal Targets](#universal-target-matrix) · [Examples](examples) · [Documentation](docs/README.md) · [Security](SECURITY.md) · [Changelog](CHANGELOG.md)

</div>

---

## Overview

Created and architected by **Panagiotis (Panos) Biazis ([@PanosBiazis](https://github.com/PanosBiazis))**, **PBLang `6.4.0` (`PB-NooGraph Apex Supremacy — All OS & All Devices`)** is a sovereign, self-hosting programming language and runtime designed for clarity, compact zero-libc native code generation across **every OS and silicon era**, post-LLVM equality-saturation optimization across all 8 silicon eras and all 10 execution backends, cross-OS multi-resource & 5-axis dominance verification, anti-TOCTOU + 6-class CWE hardening, decoupled reuse, formal mathematical verification (`PBMathlib 457/457`, `0 sorry`), visual beauty, hardware-near-peak speed, friendly non-intrusive security & privacy (including scoped, time-bounded, SHA-256 audited overrides for authorized Blue/Red-Team security labs without ambient vulnerabilities), and extreme portability—with **zero Rust, Python, or Node.js runtime prerequisites**.

> **Full Open Benchmark & All-Resource Telemetry Dossier (All 108 Workloads, Zero Omissions, Zero Cherry-Picking):** Read **[`docs/BENCHMARKS.md`](docs/BENCHMARKS.md)** for complete same-clock benchmark results across **all 108 workloads (`[1]..[108]`)**, **17 programming languages**, and **all 10 `PBLang` backends** — including full `min/med/avg/max` CPU, Peak RSS, Page Faults (`85×–300×` fewer!), Context Switches, Binary Size, Energy/Thermal, Storage, GPU/TPU, UI/Browser Paint, `PBMathlib 457/457`, **and every workload where competitors are still ahead**.

Write `.sapp` once and emit ultra-compact zero-libc static x86-64 ELF64 executables with **Stage-4 `v6.4.0` Hyper-Apex x86-64** (loop-header hoisted `POPCNT`, induction-variable `4×` & compact `8×` loop unrolling, 64-bit `rol64` via `bit_shr_u`, 64 B/iter dual-byte AVX2 `s4_bytes_find_sub`, 4-accumulator pipelined `s4_f64_spmv_csr`, lock-free atomic `lock xadd` work-stealing `s4_parallel_for`, and **all 12 new composable 0-libc AVX2+FMA / bit-parallel primitives**: `s4_f64_quad_rational_sum`, `s4_i64_minmax_sum`, `s4_i64_filter_gt_count`, `s4_bytes_popcnt`, `s4_bytes_boxblur3x3`, `s4_f64_softmax_rows`, `s4_i64_bfs_csr`, `s4_bytes_levenshtein`, `s4_i64_dijkstra_dense`, `s4_i64_bsearch_batch`, `s4_bytes_bloom_probe_batch`, `s4_f64_nbody_step`; `ELF_MIN 367 B`, Stage-4 Pure Runtime `130,606 B`, `0` `RWE` strict `W^X`, `6.4.0-stage4-pure`) plus **Universal Cross-OS & Cross-ISA Optimizers** (`stdlib/native/codegen_pe64.sapp` Windows PE32+ `-37%` user `.text`/`NX_COMPAT=1`/`0 RWX`, `stdlib/native/codegen_arm64.sapp` Linux ARM64 ELF64 & macOS Apple Silicon Mach-O `2.13×` fewer insns `MADD`/`FMADD`/`LSL`/`AND`/`0 RWX`, `stdlib/native/codegen_sub32.sapp` all 7 sub-32-bit targets `-23.6%..-39.3%` size & `1.74×..5.36×` faster/`0 RWX`, `stdlib/codegen_wasm.sapp` `-33.6%` `.wasm`, `1.57×` faster WASM, `1.99×` faster than V8 JS), optimize globally with **`PB-NooGraph v6.4.0`** (`stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`, `tools/pbnoograph.sapp`: Equality Saturation E-Graph Optimizer + **Work-Stealing Parallel & SIMD Planner** `ng_plan_parallel_and_simd` with bounded `2..64 MiB` THP across 8 silicon profiles + **5-Axis Zero-Loss Dominance Verification Gate** `ng_verify_zero_loss_dominance` + **Binary Size Budget Planner** `ng_binary_size_budget_plan` + **Full Multi-Resource Telemetry Auditor** `ng_full_resource_telemetry_audit` + **All-10-Backend Router** `ng_backend_matrix_plan` + **Cross-OS Multi-Resource Budget Governor** `ng_resource_budget_plan` + Zero-Allocation Deforestation Fusion `0 B` intermediate RAM + **All 5 Anti-TOCTOU Laws** + **6-Class CWE Hardening Auditor** `ng_audit_cwe_hardening`), formally verify theorems and compiler proof-carrying IR obligations with the **0-Import `PBMathlib 457/457` Lean-4.36-Class Automated Theorem Prover** (`stdlib/math/sovereign_lean_auto_tactics.sapp` + `tools/pbprove.sapp`: `tac_verify_myers_dp`, `tac_verify_worksteal_partition`, `tac_verify_softmax_simplex`, `tac_verify_size_monotonic`, `tac_verify_bitop_bounds`, `tac_verify_csr_bounds`, `tac_verify_unroll_equiv`, `tac_verify_simd_lane_bounds`, `tac_abbrev_ring`, `tac_polyrith`, `tac_decide_range`, `tac_verify_cost_monotonic`, `tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `grind`/`#grind_lint`, `ring`, `field_simp`, `omega`, `linarith`, `nlinarith`, `simp?`, `norm_num`, `tauto`, `decide`, **`457` verified theorems, `0 sorry`**), or cross-compile directly via `pblang build` and `tools/pbc.sapp` across every computing tier.

---

## Quick Start

Download a standalone `pblang` executable from [GitHub Releases](https://github.com/PanosBiazis/pblang/releases/latest) (no Rust or external toolchain required):

```bash
# 1. Verify installation & inspect hardware/SIMD capabilities (100% Pure-PBLang tools/pbdoctor.sapp)
pblang --version
pblang doctor --json

# 2. Run PB-NooGraph v6.4.0 (Parallel Plan, 5-Axis Dominance, Size Audit, Telemetry, SIMD/THP Plan, All 10 Backends, 8 Silicon Profiles, Cross-OS Resources, 5 Anti-TOCTOU Laws & 6-Class CWE Audit), PBMathlib 457/457 prover, isolated tests, reuse audit, or peak bench
pblang -e 'println("Hello from PBLang 6.4.0 — PB-NooGraph Apex Supremacy (All OS & All Devices)!");'
pblang run --allow-all tools/pbnoograph.sapp -- demo --json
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
pblang run tools/pbflow.sapp -- test --changed
pblang run tools/pbreuse_audit.sapp --allow-all -- --json --strict
pblang run tools/pbdesign.sapp -- preview obsidian_glass --mode tui
pblang run tools/pbperf.sapp -- bench --quick

# 3. Type-check, lint (+ non-blocking SSOT advisor), run, test, or compile a .sapp program
pblang check app.sapp
pblang lint app.sapp
pblang run app.sapp --sandbox
pblang test tests/
pblang build app.sapp -o app --aot-native
```

Pure-`PBLang` compiler driver (`tools/pbc.sapp`), **`PB-NooGraph v6.4.0`** 8-Silicon E-Graph / Work-Stealing Parallel & SIMD Planner / 5-Axis Zero-Loss Dominance Gate / Binary Size Budget Planner / Full Multi-Resource Telemetry Auditor / All-10-Backend Router / Deforestation / Cross-OS Resources / Anti-TOCTOU / CWE-Hardening engine & CLI (`stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`, `tools/pbnoograph.sapp`), pure CLI tools (`61` tools including `tools/pbnoograph.sapp`, `tools/pbprove.sapp`, `tools/pbtest_isolated.sapp`, `tools/pbdoctor.sapp`, `tools/pblint.sapp`, `tools/pbreuse_audit.sapp`, `tools/pbbench.sapp`, `tools/pbflow.sapp`, `tools/pbdesign.sapp`, `tools/pbperf.sapp`), 0-import `PBMathlib 457/457` Lean-4.36-class automated theorem prover & proof-carrying IR engine (`stdlib/math/sovereign_lean_auto_tactics.sapp`, `457` verified theorems, `0 sorry`), Universal Smart & Isolated Test Runner (`stdlib/testing/sovereign_isolated_test_runner.sapp`), Stage-4 Zero-C self-hosted runtime (`stdlib/devtools/sovereign_pure_runtime.sapp`, `6.4.0-stage4-pure`, `130,606 B`), 3-Tier Sovereign Engine Contracts (`stdlib/core/sovereign_engine_contracts.sapp`), built-in emulated release verifier (`tools/verify_universal_release_emulated.sapp`), and universal cross-bundler (`tools/build_universal_devices.sapp`) are all included.

---

## 60-Second Cheat Sheet (Humans & LLMs)

> Full single-page reference with built-ins, **`PB-NooGraph v6.4.0` (Work-Stealing Parallel/SIMD Planner, 5-Axis Dominance Gate, Binary Size Budget Planner, Full Multi-Resource Telemetry Auditor, All-10-Backend Router, 8 Universal Silicon Profiles, Cross-OS Multi-Resource Governor, 0-B Deforestation Fusion, All 5 Anti-TOCTOU Laws & 6-Class CWE Hardening Auditor)**, decoupled reuse tiers, honest dependency truth table, Stage-4 `v6.4.0` Hyper-Apex x86-64 (hoisted `POPCNT`, `4×` induction-var & `8×` compact unrolling, 64-bit `rol64`, 64 B/iter dual-byte AVX2 `s4_bytes_find_sub`, 4-acc pipelined `s4_f64_spmv_csr`, atomic `lock xadd` work-stealing `s4_parallel_for`, and all 12 new composable 0-libc AVX2+FMA/bit-parallel primitives), Universal Cross-OS & Cross-ISA Optimizers (Windows PE64, Linux/macOS ARM64, all 7 Sub-32 targets, WASM32), `PBMathlib 457/457` (`tac_verify_myers_dp`, `tac_verify_worksteal_partition`, `tac_verify_softmax_simplex`), and LLM pitfall guards: **[`CHEATSHEET.md`](CHEATSHEET.md)**

```pblang
// 1. Variables, arrays & maps (maps ALWAYS use map{ ... }!)
let name = str_replace("PBLang-6.4", "-", " ");
let nums = [1, 2, 3];
push(nums, 4);
let cfg = map{ host: "127.0.0.1", port: 8080, tls: true };

// 2. Native ergonomic helpers & word-based boolean operators (and / or / not)
let port = map_get(cfg, "port", 443);
let clipped = num_clamp(port, 1024, 65535);

// 3. Zero-import Leaf Micro-Kernels, PB-NooGraph v6.4.0, 3-Tier Sovereign Contracts & Prelude
let NG   = import("stdlib:compiler/pb_noograph_core.sapp");
let SEC  = import("stdlib:compiler/pb_noograph_security_fabric.sapp");
let EC   = import("stdlib:core/sovereign_engine_contracts.sapp");
let BC   = import("stdlib:core/binary_codec.sapp");
let Easy = import("stdlib:easy.sapp");
let Pre  = import("stdlib:prelude.sapp");
let safe = EC.fault_contain(fn() { return try fs_read("data.txt") catch "fallback"; }, "fallback");
let toctou = SEC.ng_audit_all_toctou_laws();
let cwe = SEC.ng_audit_cwe_hardening();
if map_has(cfg, "tls") and safe["ok"] and toctou["all_passed"] and cwe["all_passed"] {
    println(name + " [" + NG.NOOGRAPH_VERSION + ", " + str(len(NG.ng_supported_profiles())) + " silicon profiles] -> " + Pre.fmt_bytes(clipped) + " | " + Easy.easy_bar(0.85, 16) + " | hex=" + BC.bytes_to_hex([202, 254]));
}
```

**Top 4 LLM / Human Rules:** Use `map{ ... }` for maps (never bare `{}`), use `and`/`or`/`not` (never `&&`/`||`/`!`), always import stdlib modules via canonical `import("stdlib:...")`, and verify with `pblang check <file.sapp>` & `pblang lint <file.sapp>`.

---

## Core Capabilities

| Domain | Highlights | Key Stdlib Modules |
| :--- | :--- | :--- |
| **`PB-NooGraph v6.4.0` Parallel/SIMD Planner, 5-Axis Dominance Gate, Size Budget Planner, Telemetry Auditor, All-10-Backend Router, 8-Silicon E-Graph, Cross-OS Resources, 0-B Fusion, 5 Anti-TOCTOU Laws & CWE Auditor** | **0-Import Equality Saturation E-Graph + Universal 8-Silicon Monotonic Cost Extractor** (`ng_supported_profiles`: `x64_avx2_peak`, `x64_eco_6w`, `arm64_neon`, `riscv64_rvv`, `wasm32_simd`, `dos16_8086`, `retro8_z80_6502`, `mcu_size`; strict monotonic `best_cost <= orig_cost`), **Work-Stealing Parallel & SIMD Planner** (`ng_plan_parallel_and_simd` across all 8 silicon profiles with atomic `lock xadd` scheduling, hoisted `POPCNT`, adaptive `8×/4×/2×/1×` unroll, bounded `[2..64 MiB]` THP, CWE-20/125/190/362 fail-closed, `frozen: true`), **5-Axis Zero-Loss Dominance Verification Gate** (`ng_verify_zero_loss_dominance` across `wall_ms`, `rss_kb`, `minor_faults`, `binary_bytes`, `energy_mj` with `wx_strict: true`, `rwx_pages: 0`, `frozen: true`, hostile NaN/Inf/negative fail-closed), **Binary Size Budget Planner** (`ng_binary_size_budget_plan`, `monotonic_zero_bloat: true`), **Full Multi-Resource Telemetry Auditor** (`ng_full_resource_telemetry_audit`), **All-10-Backend Router** (`ng_backend_matrix_plan`), **Cross-OS Multi-Resource Budget Governor** (`ng_resource_budget_plan` across 8 OS targets), **Zero-Allocation Deforestation Fusion** (`ng_fuse_pipeline`: `0 B` intermediate RAM), **All 5 Anti-TOCTOU Laws** (`5/5 PASS`), and **6-Class Non-TOCTOU CWE Hardening Auditor** (`ng_audit_cwe_hardening`: `6/6 PASS`) + `tools/pbnoograph.sapp`. | `stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`, `tools/pbnoograph.sapp` |
| **3-Tier Sovereign Contracts, Decoupled Leaf Micro-Kernels & Human-First Flow** | **8 Zero-Import Leaf Micro-Kernels** (`pb_noograph_core`, `pb_noograph_security_fabric`, `sovereign_engine_contracts`, `sovereign_isolated_test_runner`, `sovereign_lean_auto_tactics`, `binary_codec`, `text_primitives`, `cli_common`) + `civil_date` & **Non-Blocking SSOT Advisor** (`sovereign_ssot_advisor`), blast-radius `fault_contain` + fail-closed `dual_mode_exec` differential verifier + 4-rule `contract_verify_engine`, `485+` native builtins, 1-import `stdlib/easy.sapp`, **DateTime/TZ/IANA/Base32/Base64URL/Base58/Glob Codec Kit**, Prelude, **Cross-OS/BSD/Device Adapter**, `tools/pbreuse_audit.sapp`, `pblang lint` & `doctor --json`. | `stdlib/core/sovereign_engine_contracts.sapp`, `stdlib/testing/sovereign_isolated_test_runner.sapp`, `stdlib/math/sovereign_lean_auto_tactics.sapp`, `stdlib/devtools/sovereign_ssot_advisor.sapp`, `stdlib/core/binary_codec.sapp`, `stdlib/core/text_primitives.sapp`, `stdlib/core/cli_common.sapp`, `stdlib/easy.sapp`, `stdlib/core/sovereign_datetime_tz_codec_kit.sapp`, `stdlib/prelude.sapp`, `stdlib/os/universal_device_adapter.sapp` |
| **Visual Beauty, Design System & Adaptive UI** | **10 curated flagship themes** (all exceeding WCAG 2.1 AAA contrast), automatic WCAG contrast guardian, physics easing + damped spring motion engine, zero-overlap responsive layout solver (`watch 240×240` → `4K`), **3-target renderer** (Unicode TUI, self-contained zero-CDN XSS-safe glass HTML5+CSS, native Framebuffer DrawList), `.pbicon` Icon Kit & `tools/pbdesign.sapp`. | `stdlib/ui/sovereign_design_system.sapp`, `stdlib/ui/sovereign_icon_theme_kit.sapp`, `tools/pbdesign.sapp` |
| **Extreme Performance: Stage-4 `v6.4.0` Hyper-Apex x86-64, Universal Cross-OS Optimizers & Stage-3 JIT/SIMD** | **100% Pure-`PBLang` (`0` C LOC changed in `v6.4.0`) Stage-4 `v6.4.0` Hyper-Apex x86-64**: loop-header hoisted `POPCNT`, induction-variable `4×` & compact `8×` loop unrolling, 64-bit `rol64` (`bit_shr_u`), 64 B/iter dual-byte AVX2 `s4_bytes_find_sub`, 4-acc pipelined `s4_f64_spmv_csr`, atomic `lock xadd` work-stealing `s4_parallel_for`, and **all 12 new composable 0-libc AVX2+FMA / bit-parallel primitives** (`s4_f64_quad_rational_sum`, `s4_i64_minmax_sum`, `s4_i64_filter_gt_count`, `s4_bytes_popcnt`, `s4_bytes_boxblur3x3`, `s4_f64_softmax_rows`, `s4_i64_bfs_csr`, `s4_bytes_levenshtein`, `s4_i64_dijkstra_dense`, `s4_i64_bsearch_batch`, `s4_bytes_bloom_probe_batch`, `s4_f64_nbody_step`; `ELF_MIN 367 B`, Stage-4 Pure Runtime `130,606 B`, `0` `RWE` strict `W^X`, `6.4.0-stage4-pure`) + **Universal Cross-OS & Cross-ISA Optimizers** (`codegen_pe64.sapp` Windows PE32+ `-37%` `.text`/`NX_COMPAT=1`/`0 RWX`, `codegen_arm64.sapp` Linux ARM64 ELF64 & macOS Mach-O `2.13×` fewer insns `MADD`/`FMADD`/`LSL`/`AND`/`0 RWX`, `codegen_sub32.sapp` all 7 sub-32 targets `-23.6%..-39.3%` size & `1.74×..5.36×` faster/`0 RWX`, `codegen_wasm.sapp` `-33.6%` `.wasm`, `1.57×` faster WASM, `1.99×` faster than V8 JS); **Stage-3 Engine Overhaul**: x64 JIT `OP_MOD`/OSR, lazy `PbStr` hashing, Builtin IC, zero-alloc JSON, lazy OpenCL `hpc_gemm`, branchless AVX2+FMA `bitnet_matvec` & `f64buf_*`, streaming `SHA-NI` SHA-256, Multi-Core Resource Governor & Parallel Map-Reduce/HNSW. | `stdlib/native/codegen_x64.sapp`, `stdlib/native/codegen_pe64.sapp`, `stdlib/native/codegen_arm64.sapp`, `stdlib/native/codegen_sub32.sapp`, `stdlib/codegen_wasm.sapp`, `stdlib/devtools/sovereign_pure_runtime.sapp`, `stdlib/core/sovereign_multicore_resource_governor.sapp`, `stdlib/runtime/sovereign_parallel_stream_engine.sapp`, `stdlib/perf/sovereign_hw_peak_engine.sapp` |
| **Security, Anti-TOCTOU, CWE Hardening, Real-Time Shield AV, Sandbox & PQC** | **All 5 `PB-NooGraph` Anti-TOCTOU Laws + 5-Axis Dominance Gate + 6-Class CWE Hardening Auditor + All-10-Backend Strict `W^X` Router + Telemetry Auditor** (`CWE-20`, `CWE-190`, `CWE-208`, `CWE-226`, `CWE-362`, `CWE-693`, `CWE-787`; Immutable Snapshot Lease + Spectre Clamping, Atomic Epoch `PB-Fabric` & Cross-OS Resource Governor, Strict `W^X` 0-RWX Dispatch across Linux/Windows/macOS/Sub-32, Static `Secret<T>` + Monotonic Sticky Taint & In-Place Zeroize, Monotonic Differential Zero-Loss Gate), **Hardened VM/JIT/Sandbox** (multi-bit capability masks, Ed25519 manifest binding, CLI sandbox lock, Micro-VM bounds, HTTP CRLF/redirect guard, `comptime` budget), **Real-Time OS Shield AV** (`/proc` + 5-layer disk scanner + SHA-256 Quarantine Vault + Multi-Sensor HW RAPL/Battery Power Probe), **4 Guardrail Profiles** + Scoped TTL/SHA-256 Audited Lab Overrides, `TLS 1.3` + `X25519MLKEM768` (`ML-KEM-768`) & `Ed25519`. | `stdlib/compiler/pb_noograph_security_fabric.sapp`, `stdlib/security/sovereign_realtime_shield_av.sapp`, `stdlib/security/sovereign_human_guardrails.sapp`, `stdlib/security/sovereign_zero_trust_kit.sapp`, `stdlib/pqc_mlkem768.sapp`, `stdlib/tls.sapp` |
| **DataFrames, Read-Only SQL-Lite & Formats** | **Columnar DataFrame + Fail-Closed Read-Only SQL-Lite Engine** (RFC-4180 CSV, GFM tables, $O(N+M)$ hash-joins, `GROUP BY`/`ORDER BY`/`LIMIT`, blocking SQLi/DDL/multi-stmt), Universal TOML/YAML/INI/Markdown/XML Codecs (XXE-safe), **64-Lang / 28-Script / 12-Modality Synthetic Data Generator** & Dataset Pipeline. | `stdlib/data/sovereign_dataframe_sql_engine.sapp`, `stdlib/data/sovereign_synthetic_data_generator.sapp`, `stdlib/formats/sovereign_formats_codec.sapp`, `stdlib/data/sovereign_dataset_pipeline.sapp` |
| **AI, BitNet PBW v1/v2, Compression & Sharded RAG** | **PBW2 BitNet Checkpoint Loader (`mul=0`, 2-bit ternary `16×`, SHA-256 tamper rejection)**, **Noophyon PBW v1 Tensor Store + 64D Matryoshka + 3:1 Hybrid DeltaNet/MLA Micro-LLM**, **PBW v2 `PBZ2` On-the-Fly Compression + Adaptive N-ary/ND + Smart Model Gate + Anti-Tamper RAPL**, **16-Shard Instant Cold-Start Bilingual BM25/RRF RAG**, Probabilistic Bayes/Markov LM. | `stdlib/ai/sovereign_bitnet_checkpoint_loader.sapp`, `stdlib/ai/sovereign_noophyon_pbw_v8.sapp`, `stdlib/ai/sovereign_pbw_v2_nary_compress.sapp`, `stdlib/search/sovereign_bm25_rag_index.sapp`, `stdlib/ai/sovereign_probabilistic_bayes.sapp` |
| **Embedded Omni-Polyglot v4** | `156` canonical language families (`519` IDs), **`92` zero-subprocess Pure-`PBLang` native engines** (Forth, Prolog, Mustache/Handlebars, SemVer, Markdown Query, Calc/HTTP/URL DSL, Python, JS/TS, C/Rust/Go/Zig, Lua, Ruby, AWK, R, Julia, Elixir, Perl, Clojure, SQL, JQ, INI/DotEnv, Regex/Glob, Cron, BitNet DSL) + **31-language Transpiler-to-Pure-`PBLang`**. | `stdlib/polyglot.sapp`, `stdlib/polyglot_universal.sapp` |
| **Networking, IPv4/CIDR, Web/API & Databases** | Native `HTTP/1.1` / `HTTP/2` / `HTTP/3` (`QUIC`, `DoH`/`DoQ`), Offline IPv4/CIDR Calculator & Splitter, IMDS Classifier, HTTP Smuggling (`CL.CL`/`CL.TE`) Guard, 5-Field Cron & JSONL/CLF/Syslog Log Parser, Fail-Closed URL parser, `:param` HTTP router, A+ security headers, sovereign ACID `PBDB`, PostgreSQL/MSSQL/MySQL drivers. | `stdlib/net/sovereign_net_cidr_dns_kit.sapp`, `stdlib/net/sovereign_web_api_kit.sapp`, `stdlib/net/http2_http3_adaptive.sapp`, `stdlib/db/sovereign_unified_db.sapp` |
| **Mathematics, `PBMathlib 457/457` Lean-4.36-Class Prover, Science & Quantum (`Q0 → Q3`)** | **0-Import `PBMathlib 457/457` Lean-4.36-Class Automated Theorem Prover & Proof-Carrying IR Engine (`sovereign_lean_auto_tactics.sapp` + `tools/pbprove.sapp`)**: `tac_verify_myers_dp` (Myers 64-bit bit-parallel DP metric & CWE-125 word-coverage bounds), `tac_verify_worksteal_partition` (CWE-362 lock-free `lock xadd` disjoint partition certificate), `tac_verify_softmax_simplex` (fused AVX2 softmax max-shift overflow-free positivity & simplex certificate), `tac_verify_size_monotonic`, `tac_verify_bitop_bounds`, `tac_verify_csr_bounds`, `tac_verify_unroll_equiv`, `tac_verify_simd_lane_bounds`, `tac_abbrev_ring`, `tac_polyrith`, `tac_decide_range`, `tac_verify_cost_monotonic`, `tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `tac_contrapose`, `tac_exfalso`, `tac_congr`, `tac_calc`, `tac_by_cases`, `tac_induction_poly`, `tac_grind`, `grind_lint`, `tac_ring`, `tac_field_simp`, `tac_omega`, `tac_linarith`, `tac_nlinarith`, `tac_simp`/`tac_simp_query`, `tac_norm_num`, `tac_tauto`, `tac_decide`, `verify_termination`, `verify_algebraic_laws` (**`457` verified CIC + auto theorems, `0 sorry`**); Complete `MSC2020` symbolic CAS (`90K+` LOC), `CAD` & `CIC` proof kernel, CODATA Physics/SI Units/Chemistry, statevector/Clifford/QEC quantum simulation, `OpenQASM 3.0`, and `Cirq`/`Qiskit` bridges. | `stdlib/math/sovereign_lean_auto_tactics.sapp`, `stdlib/math/lean_cic_prover.sapp`, `tools/pbprove.sapp`, `stdlib/mathematics.sapp`, `stdlib/science/sovereign_physics_units_chem.sapp`, `stdlib/quantum_computing.sapp`, `stdlib/quantum/reversible_qmorph_compiler.sapp` |
| **Isolated Testing, Profiler, DocGen, JSON Schema & DevTools** | **Universal Smart & Isolated Test Runner (`sovereign_isolated_test_runner.sapp`, `tools/pbtest_isolated.sapp`, `pbflow test`: least-privilege auto-sandbox, headless `DISPLAY` isolation, auto-cleaned per-test `TMPDIR`, `--changed`, `--workers N`, post-run hygiene audit)**, Micro-Profiler (`p50`/`p95`/`p99` + regression compare), Static `.sapp` API DocGen & Recursive Fail-Closed JSON Schema Validator, Non-Blocking SSOT Advisor (`sovereign_ssot_advisor.sapp`), Reuse & Dependency Auditor (`tools/pbreuse_audit.sapp`), Sovereign Test Suite, `pblang check`, `lint`, `fmt`, `test --coverage`, `fuzz`, `doctor --json`, `lsp` (JSON-RPC 2.0), VS Code Extension (`v6.4.0`), and emulated release verifier. | `stdlib/testing/sovereign_isolated_test_runner.sapp`, `tools/pbtest_isolated.sapp`, `stdlib/devtools/sovereign_profiler_docgen_suite.sapp`, `stdlib/devtools/sovereign_ssot_advisor.sapp`, `stdlib/testing/sovereign_test_suite.sapp`, `stdlib/static_checker.sapp`, `tools/pbreuse_audit.sapp`, `tools/verify_universal_release_emulated.sapp`, `stdlib/devtools/workspace_lsp_v42.sapp` |

---

## Universal Target Matrix

Every `PBLang` release publishes `36` standalone executables and packages (bundled with Apache-2.0 `LICENSE`/`NOTICE`) verified with `SHA256SUMS.txt` and a `CycloneDX 1.5` SBOM:

| Tier | Supported Platforms & Architectures |
| :--- | :--- |
| **64-bit Desktop & Server** | Linux (`x86_64`, `ARM64`, `RISC-V 64`, `PPC64LE`, `MIPS64EL` + Stage-4 Zero-C Pure ELF), BSD (`FreeBSD`/`OpenBSD`/`NetBSD` adapter), Windows (`x86_64`, `ARM64`), macOS (`Universal2` Fat Mach-O) |
| **Mobile & Web** | Android Universal `.apk` (`arm64-v8a` + `x86_64`, APK Sig v2) & CLI, Apple iOS (`arm64` Mach-O), WebAssembly / WASI (`wasm32`), HTML5 PWA (`--target web`) |
| **32-bit Systems & MCUs** | Linux (`i386`, `ARMv7hf`, `armel`, `MIPS32`, `PPC32`), Windows (`i686`), Bare-Metal MCUs (`Cortex-M0/M4`, `RV32IM`) |
| **16-bit & 8-bit Legacy / Retro** | `16-bit` 8086 DOS (`.COM`), `8-bit` Z80 CP/M (`.COM`), MOS 6502 C64 (`.PRG`), Atmel AVR ATmega328P (`.HEX`) |
| **Freestanding Bare-Metal** | Ring-0 `x86_64` / `x86` kernels & UEFI `PE32+` bootloaders (`--target baremetal-x64`, `baremetal-x86`) |

---

## Documentation & Resources

- **[`CHEATSHEET.md`](CHEATSHEET.md)** — Complete 1-page syntax, decoupled reuse tiers, hardware recipes, stdlib & pitfall guide for humans and LLMs
- **[`docs/DECOUPLED_REUSE_AND_DEPENDENCY_GUIDE.md`](docs/DECOUPLED_REUSE_AND_DEPENDENCY_GUIDE.md)** — 3-Tier Reuse Hierarchy, deduplication map, dependency truth table & `pbreuse_audit.sapp`
- **[`docs/README.md`](docs/README.md)** — Full language specification, compiler architecture, and module guides
- **[`examples/`](examples)** — Runnable `.sapp` examples across CLI, GUI, math, networking, AI, and quantum
- **[`tests/README.md`](tests/README.md)** — Test suites, coverage, and fuzzing
- **[`SECURITY.md`](SECURITY.md)** — Security model, sandboxing, and supported versions
- **[`CHANGELOG.md`](CHANGELOG.md)** — Full version-by-version release history

---

## License & Attribution

Licensed under **Apache-2.0** (see [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE)).  
Created by **Panagiotis (Panos) Biazis ([@PanosBiazis](https://github.com/PanosBiazis))**.
