<div align="center">

<img src="assets/brand/icon.svg" width="96" height="96" alt="PBLang icon" />

# PBLang `6.8.0`

**Self-Hosting, Zero-Dependency Universal Programming Language (`.sapp`) — `Sovereign Stage-4 & Zero-SPOF` Era**  
*One clean language from `8-bit` MCUs and bare-metal `Ring-0` OS kernels to Desktop, Mobile, Web, AI & Quantum (`Q0 → Q3`) — now with Stage-4 SSA+LSRA+AVX2/ARM64 `0`-libc Native Optimizer, Pure-`PBLang` Autograd/Ternary Engine, Universal UI Vision/Temporal/Privacy QA `v3.0`, Zero-SPOF A/B + Golden-LTS Anti-Cascade Resilience, Opt-In Formal Contracts (`//@requires`/`//@ensures`/`//@invariant`/`//@bounds`), and Dual-ISA (`x86-64` & `ARM64`) ELF64 Binary Verification.*

[![Release](https://img.shields.io/badge/release-v6.8.0-0A84FF?style=for-the-badge)](https://github.com/PanosBiazis/pblang/releases/tag/v6.8.0)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache_2.0_%2B_NOTICE-2EA043?style=for-the-badge)](LICENSE)
[![Cheat Sheet](https://img.shields.io/badge/Cheat_Sheet-Humans_%26_LLMs-10B981?style=for-the-badge)](CHEATSHEET.md)
[![Benchmarks](https://img.shields.io/badge/Benchmarks-All_108_Workloads_%C3%97_17_Languages_(All_Resources)-F59E0B?style=for-the-badge)](docs/BENCHMARKS.md)
[![Targets](https://img.shields.io/badge/Targets-64%2F32%2F16%2F8--bit_%7C_BSD_%7C_Mobile_%7C_WASM_%7C_Ring--0-8A2BE2?style=for-the-badge)](#universal-target-matrix)
[![Security](https://img.shields.io/badge/Security-Anti--TOCTOU_%2B_6_CWE_%2B_TLS_1.3_%2B_ML--KEM--768-00C7B7?style=for-the-badge)](SECURITY.md)

[Quick Start](#quick-start) · [Current Status & Verified Scope](#current-status--verified-scope) · [Open Benchmarks (108 Workloads × 17 Languages)](docs/BENCHMARKS.md) · [Cheat Sheet (Humans & LLMs)](CHEATSHEET.md) · [Decoupled Reuse Guide](docs/DECOUPLED_REUSE_AND_DEPENDENCY_GUIDE.md) · [Core Capabilities](#core-capabilities) · [Universal Targets](#universal-target-matrix) · [Examples](examples) · [Documentation](docs/README.md) · [Ideas & Roadmap](docs/IDEAS_AND_FUTURE_ROADMAP.md) · [Security](SECURITY.md) · [Changelog](CHANGELOG.md)

</div>

---

## Overview

Created and architected by **Panagiotis (Panos) Biazis ([@PanosBiazis](https://github.com/PanosBiazis))**, **PBLang `6.8.0` (`Sovereign Stage-4 & Zero-SPOF`)** is a sovereign, self-hosting programming language and runtime designed for clarity, compact zero-libc native code generation across **every OS and silicon era**, opt-in compile-time formal contracts (`//@requires`/`//@ensures`/`//@invariant`/`//@assert`/`//@bounds` discharged via `tac_auto_super` with Proof-Driven Bounds-Check Elimination certificates) plus zero-dependency Dual-ISA (`x86-64` & `ARM64`) ELF64 `W^X`/encoding/branch-bounds/privilege verification (`pbc --verify`, `pbprove verify_contracts`, `pbprove verify_isa`), post-LLVM equality-saturation optimization across all 8 silicon eras and all 10 execution backends, cross-OS multi-resource & aggregate total-sweep dominance certification, anti-TOCTOU + 6-class CWE hardening, decoupled reuse, landmark formal mathematical verification (**`PBMathlib 507/507`, `0 sorry`**), visual beauty, hardware-near-peak speed, friendly non-intrusive security & privacy (including scoped, time-bounded, SHA-256 audited overrides for authorized Blue/Red-Team security labs without ambient vulnerabilities), and extreme portability—with **zero Rust, Python, or Node.js runtime prerequisites**.

> **Full Open Benchmark & All-Resource Telemetry Dossier (All 108 Workloads, Zero Omissions, Zero Cherry-Picking):** Read **[`docs/BENCHMARKS.md`](docs/BENCHMARKS.md)** for complete same-clock benchmark results across **all 108 workloads (`[1]..[108]`)**, **17 programming languages**, and **all 10 `PBLang` backends** — including full `min/med/avg/max` CPU, Peak RSS, Page Faults (`85×–300×` fewer!), Context Switches, Binary Size, Energy/Thermal, Storage, GPU/TPU, UI/Browser Paint, `PBMathlib 507/507`, **and every workload where competitors are still ahead**.

Write `.sapp` once and emit ultra-compact zero-libc static x86-64 ELF64 executables with **Stage-4 `v6.5.0` Total-Sweep x86-64** (cached BMI1/LZCNT + AVX-512VL/AVX2 affine bitops `[90]` `13 ms`, 5/10-GPR leaf pinning `[64]` `19 ms`, 8-way prefetch `s4_i64_bsearch_batch` & `s4_bytes_bloom_probe_batch`, 32px `s4_bytes_boxblur3x3`, 128B `s4_bytes_find_sub`, AVX-512VL/Harley-Seal CSA `s4_bytes_popcnt`, and **6 new composable 0-libc hardware primitives**: `s4_i64_fill_mod_affine`, `s4_f64_mandelbrot_row`, `s4_bytes_base64_enc`, `s4_f64_gelu_vec`, `s4_i64_merge_sorted`, `s4_f64_cosine_sim`; `ELF_MIN 199 B/364 B/367 B`, Stage-4 Pure Runtime `131,459 B`, `0` `RWE` strict `W^X`, `6.5.0-stage4-pure`) plus **Universal Cross-OS & Cross-ISA 2nd-Wave Optimizers** (`stdlib/native/codegen_pe64.sapp` Windows PE32+ in-place `[rbp+disp8]`/branchless `CMOV`/inverted loops/`NX_COMPAT=1`/`0 RWX`, `stdlib/native/codegen_arm64.sapp` Linux ARM64 ELF64 & macOS Apple Silicon Mach-O `CSEL`/`CBZ`/`CBNZ`/inverted loops/`MADD`/`FMADD`/`LSL`/`0 RWX`, `stdlib/native/codegen_sub32.sapp` inverted loops & peepholes across all 7 sub-32-bit targets/`0 RWX`, `stdlib/codegen_wasm.sapp` `select`/`i64.rotl`/LICM/bottom-tested loops — `5.27×` vs V8 JS), optimize globally with **`PB-NooGraph v6.5.0`** (`stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`, `tools/pbnoograph.sapp`: Equality Saturation E-Graph Optimizer + **Total-Sweep Pass Planner** `ng_plan_total_sweep_passes` with Harley-Seal CSA & bounded `2..128 MiB` THP across all 8 silicon profiles + **Aggregate Total-Sweep Supremacy Certifier** `ng_certify_total_sweep` + **Work-Stealing Parallel & SIMD Planner** `ng_plan_parallel_and_simd` + **5-Axis Zero-Loss Dominance Verification Gate** `ng_verify_zero_loss_dominance` + **Binary Size Budget Planner** `ng_binary_size_budget_plan` + **Full Multi-Resource Telemetry Auditor** `ng_full_resource_telemetry_audit` + **All-10-Backend Router** `ng_backend_matrix_plan` + **Cross-OS Multi-Resource Budget Governor** `ng_resource_budget_plan` + Zero-Allocation Deforestation Fusion `0 B` intermediate RAM + **All 5 Anti-TOCTOU Laws** + **6-Class CWE Hardening Auditor** `ng_audit_cwe_hardening`), formally verify theorems and compiler proof-carrying IR obligations with the **Landmark 0-Import `PBMathlib 507/507` Lean-4.36-Class Automated Theorem Prover** (`stdlib/math/sovereign_lean_auto_tactics.sapp` + `tools/pbprove.sapp`: `tac_verify_base64_len`, `tac_verify_cosine_cauchy`, `tac_verify_harley_seal_popcnt`, `tac_verify_myers_dp`, `tac_verify_worksteal_partition`, `tac_verify_softmax_simplex`, `tac_verify_size_monotonic`, `tac_verify_bitop_bounds`, `tac_verify_csr_bounds`, `tac_verify_unroll_equiv`, `tac_verify_simd_lane_bounds`, `tac_abbrev_ring`, `tac_polyrith`, `tac_decide_range`, `tac_verify_cost_monotonic`, `tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `grind`/`#grind_lint`, `ring`, `field_simp`, `omega`, `linarith`, `nlinarith`, `simp?`, `norm_num`, `tauto`, `decide`, **`507` verified theorems, `0 sorry`**), or cross-compile directly via `pblang build` and `tools/pbc.sapp` across every computing tier.

---

## Current Status & Verified Scope

- **Verified & Live Today (`v6.8.0`)**:
  - Zero-dependency portable host CLI (`pblang 6.8.0`, Stage-3 C99 zero-Rust bootstrap VM + Stage-4 pure-PBLang self-hosted compiler/runtime emitters, `sovereign_pure_runtime.sapp` `165 KB` 0-libc static ELF64 with closures/decimals/try-catch/imports).
  - Zero-SPOF Anti-Cascade Resilience (`stdlib/core/sovereign_zero_spof_resilience.sapp`, `tools/sovereign_zero_spof_manager.sapp`) & Universal UI Vision/Temporal/Privacy QA `v3.0` (`stdlib/ui/sovereign_ui_vision_temporal_qa.sapp`, 0 C / 0 Python / 0 FFmpeg).
  - Pure-PBLang compiler tooling (`tools/pbc.sapp`, `tools/pbnoograph.sapp`, `tools/pbprove.sapp`, `tools/pbtest_isolated.sapp`, `tools/pbreuse_audit.sapp`, `tools/pbdoctor.sapp`), opt-in formal contracts (`//@requires`/`//@ensures`/`//@invariant`/`//@bounds`) with fail-closed BCE, Dual-ISA (`x86-64` & `ARM64`) ELF64 static verification, strict `W^X` (`0` RWX segments), and `PBMathlib 507/507` (`0 sorry`).
  - Native Linux `x86-64` execution and benchmarks (documented transparently in [`docs/BENCHMARKS.md`](docs/BENCHMARKS.md), including workloads where other toolchains are still ahead); universal cross-compiled binaries verified via release packaging and emulated verification (`tools/verify_universal_release_emulated.sapp`).
  - Local quantum statevector, Clifford, and QEC simulation plus `OpenQASM 3.0` / `Cirq` / `Qiskit` export bridges.
- **Explicit Boundaries & Future Work**:
  - The portable Stage-3 host VM bootstrap still relies on C99 (`runtime_stage3/`) until Stage-4 pure-PBLang self-hosting reaches complete host-platform parity.
  - Physical QPU execution, direct hardware ASIC/FPGA tape-out synthesis, and physical non-Linux device HIL certification are **not** claimed as locally verified in this repository; all future and aspirational items are tracked separately in **[`docs/IDEAS_AND_FUTURE_ROADMAP.md`](docs/IDEAS_AND_FUTURE_ROADMAP.md)**.

---

## Quick Start

Download a standalone `pblang` executable from [GitHub Releases](https://github.com/PanosBiazis/pblang/releases/latest) (no Rust or external toolchain required):

```bash
# 1. Verify installation & inspect hardware/SIMD capabilities (100% Pure-PBLang tools/pbdoctor.sapp)
pblang --version
pblang doctor --json

# 2. Run PB-NooGraph v6.5.0 (Total-Sweep Plan, Certify Sweep, Parallel Plan, 5-Axis Dominance, Size Audit, Telemetry, SIMD/THP Plan, All 10 Backends, 8 Silicon Profiles, Cross-OS Resources, 5 Anti-TOCTOU Laws & 6-Class CWE Audit), Landmark PBMathlib 507/507 prover, isolated tests, reuse audit, or peak bench
pblang -e 'println("Hello from PBLang 6.5.0 — PB-NooGraph Total Sweep (All OS & All Devices)!");'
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

Pure-`PBLang` compiler driver (`tools/pbc.sapp`), **`PB-NooGraph v6.5.0`** 8-Silicon E-Graph / Total-Sweep Planner & Certifier / Work-Stealing Parallel & SIMD Planner / 5-Axis Zero-Loss Dominance Gate / Binary Size Budget Planner / Full Multi-Resource Telemetry Auditor / All-10-Backend Router / Deforestation / Cross-OS Resources / Anti-TOCTOU / CWE-Hardening engine & CLI (`stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`, `tools/pbnoograph.sapp`), pure CLI tools (`61` tools including `tools/pbnoograph.sapp`, `tools/pbprove.sapp`, `tools/pbtest_isolated.sapp`, `tools/pbdoctor.sapp`, `tools/pblint.sapp`, `tools/pbreuse_audit.sapp`, `tools/pbbench.sapp`, `tools/pbflow.sapp`, `tools/pbdesign.sapp`, `tools/pbperf.sapp`), Landmark 0-import **`PBMathlib 507/507`** Lean-4.36-class automated theorem prover & proof-carrying IR engine (`stdlib/math/sovereign_lean_auto_tactics.sapp`, **`507` verified theorems, `0 sorry`**), Universal Smart & Isolated Test Runner (`stdlib/testing/sovereign_isolated_test_runner.sapp`), Stage-4 Zero-C self-hosted runtime (`stdlib/devtools/sovereign_pure_runtime.sapp`, `6.5.0-stage4-pure`, `131,459 B`), 3-Tier Sovereign Engine Contracts (`stdlib/core/sovereign_engine_contracts.sapp`), built-in emulated release verifier (`tools/verify_universal_release_emulated.sapp`), and universal cross-bundler (`tools/build_universal_devices.sapp`) are all included.

---

## 60-Second Cheat Sheet (Humans & LLMs)

> Full single-page reference with built-ins, **`PB-NooGraph v6.5.0` (Total-Sweep Planner & Aggregate Certifier, Work-Stealing Parallel/SIMD Planner, 5-Axis Dominance Gate, Binary Size Budget Planner, Full Multi-Resource Telemetry Auditor, All-10-Backend Router, 8 Universal Silicon Profiles, Cross-OS Multi-Resource Governor, 0-B Deforestation Fusion, All 5 Anti-TOCTOU Laws & 6-Class CWE Hardening Auditor)**, decoupled reuse tiers, honest dependency truth table, Stage-4 `v6.5.0` Total-Sweep x86-64 (cached BMI1/LZCNT + AVX-512VL/AVX2 affine bitops, 5/10-GPR leaf pinning, 8-way prefetch `bsearch_batch` & `bloom_probe_batch`, 32px `boxblur3x3`, 128B `find_sub`, AVX-512VL/Harley-Seal CSA `bytes_popcnt`, and 6 new composable 0-libc primitives), Universal Cross-OS & Cross-ISA 2nd-Wave Optimizers (PE64, ARM64, all 7 Sub-32 targets, WASM32 `5.27×` vs V8 JS), Landmark **`PBMathlib 507/507`** (`tac_verify_base64_len`, `tac_verify_cosine_cauchy`, `tac_verify_harley_seal_popcnt`), and LLM pitfall guards: **[`CHEATSHEET.md`](CHEATSHEET.md)**

```pblang
// 1. Variables, arrays & maps (maps ALWAYS use map{ ... }!)
let name = str_replace("PBLang-6.5", "-", " ");
let nums = [1, 2, 3];
push(nums, 4);
let cfg = map{ host: "127.0.0.1", port: 8080, tls: true };

// 2. Native ergonomic helpers & word-based boolean operators (and / or / not)
let port = map_get(cfg, "port", 443);
let clipped = num_clamp(port, 1024, 65535);

// 3. Zero-import Leaf Micro-Kernels, PB-NooGraph v6.5.0, 3-Tier Sovereign Contracts & Prelude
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
| **`PB-NooGraph v6.5.0` Total-Sweep Planner & Certifier, Parallel/SIMD, 5-Axis Dominance, Size Budget, Telemetry, All-10-Backend Router, 8-Silicon E-Graph, Cross-OS Resources, 0-B Fusion, 5 Anti-TOCTOU Laws & CWE Auditor** | **0-Import Equality Saturation E-Graph + Universal 8-Silicon Monotonic Cost Extractor** (`ng_supported_profiles`: `x64_avx2_peak`, `x64_eco_6w`, `arm64_neon`, `riscv64_rvv`, `wasm32_simd`, `dos16_8086`, `retro8_z80_6502`, `mcu_size`), **Total-Sweep Pass Planner (`ng_plan_total_sweep_passes`)** across all 8 silicon profiles (GPR pinning budgets `5`/`8`/`4`/`2`, BMI1/LZCNT, Harley-Seal CSA `>= 256 B`, bounded `2..128 MiB` THP, 8-way prefetch for `bsearch`/`bloom`, universal loop inversion, CWE-20/125/190 fail-closed, `frozen: true`), **Aggregate Total-Sweep Supremacy Certifier (`ng_certify_total_sweep`)** with strict `W^X` (`all_zero_rwx: true`, `rwx_pages: 0`, `total_sweep_certified`, `frozen: true`, hostile/NaN/`rwx!=0` fail-closed), **Work-Stealing Parallel & SIMD Planner** (`ng_plan_parallel_and_simd`), **5-Axis Zero-Loss Dominance Gate** (`ng_verify_zero_loss_dominance`), **Binary Size Budget Planner** (`ng_binary_size_budget_plan`), **Full Multi-Resource Telemetry Auditor** (`ng_full_resource_telemetry_audit`), **All-10-Backend Router** (`ng_backend_matrix_plan`), **Cross-OS Multi-Resource Budget Governor** (`ng_resource_budget_plan`), **Zero-Allocation Deforestation Fusion** (`ng_fuse_pipeline`: `0 B` intermediate RAM), **All 5 Anti-TOCTOU Laws** (`5/5 PASS`), and **6-Class Non-TOCTOU CWE Hardening Auditor** (`6/6 PASS`) + `tools/pbnoograph.sapp` (`sweep-plan`, `certify-sweep`, `parallel-plan`, `dominance`, ...). | `stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`, `tools/pbnoograph.sapp` |
| **3-Tier Sovereign Contracts, Decoupled Leaf Micro-Kernels & Human-First Flow** | **8 Zero-Import Leaf Micro-Kernels** (`pb_noograph_core`, `pb_noograph_security_fabric`, `sovereign_engine_contracts`, `sovereign_isolated_test_runner`, `sovereign_lean_auto_tactics`, `binary_codec`, `text_primitives`, `cli_common`) + `civil_date` & **Non-Blocking SSOT Advisor** (`sovereign_ssot_advisor`), blast-radius `fault_contain` + fail-closed `dual_mode_exec` differential verifier + 4-rule `contract_verify_engine`, `490+` native builtins, 1-import `stdlib/easy.sapp`, **DateTime/TZ/IANA/Base32/Base64URL/Base58/Glob Codec Kit**, Prelude, **Cross-OS/BSD/Device Adapter**, `tools/pbreuse_audit.sapp`, `pblang lint` & `doctor --json`. | `stdlib/core/sovereign_engine_contracts.sapp`, `stdlib/testing/sovereign_isolated_test_runner.sapp`, `stdlib/math/sovereign_lean_auto_tactics.sapp`, `stdlib/devtools/sovereign_ssot_advisor.sapp`, `stdlib/core/binary_codec.sapp`, `stdlib/core/text_primitives.sapp`, `stdlib/core/cli_common.sapp`, `stdlib/easy.sapp`, `stdlib/core/sovereign_datetime_tz_codec_kit.sapp`, `stdlib/prelude.sapp`, `stdlib/os/universal_device_adapter.sapp` |
| **Visual Beauty, Design System & Adaptive UI** | **10 curated flagship themes** (all exceeding WCAG 2.1 AAA contrast), automatic WCAG contrast guardian, physics easing + damped spring motion engine, zero-overlap responsive layout solver (`watch 240×240` → `4K`), **3-target renderer** (Unicode TUI, self-contained zero-CDN XSS-safe glass HTML5+CSS, native Framebuffer DrawList), `.pbicon` Icon Kit & `tools/pbdesign.sapp`. | `stdlib/ui/sovereign_design_system.sapp`, `stdlib/ui/sovereign_icon_theme_kit.sapp`, `tools/pbdesign.sapp` |
| **Extreme Performance: Stage-4 `v6.5.0` Total-Sweep x86-64, Cross-OS 2nd-Wave Optimizers & Stage-3 JIT/SIMD** | **100% Pure-`PBLang` (`0` C LOC changed in `v6.5.0`) Stage-4 `v6.5.0` Total-Sweep x86-64**: cached BMI1/LZCNT + AVX-512VL/AVX2 affine bitops (`[90]` `13 ms`), 5/10-GPR leaf pinning (`[64]` `19 ms`), 8-way prefetch `s4_i64_bsearch_batch` & `s4_bytes_bloom_probe_batch`, 32px `s4_bytes_boxblur3x3`, 128B `s4_bytes_find_sub`, AVX-512VL/Harley-Seal CSA `s4_bytes_popcnt`, and **6 new composable 0-libc primitives** (`s4_i64_fill_mod_affine`, `s4_f64_mandelbrot_row`, `s4_bytes_base64_enc`, `s4_f64_gelu_vec`, `s4_i64_merge_sorted`, `s4_f64_cosine_sim`; `ELF_MIN 199 B/364 B/367 B`, Stage-4 Pure Runtime `131,459 B`, `0` `RWE` strict `W^X`, `6.5.0-stage4-pure`) + **Universal Cross-OS & Cross-ISA 2nd-Wave Optimizers** (`codegen_pe64.sapp` in-place `[rbp+disp8]`/branchless `CMOV`/inverted loops/`NX_COMPAT=1`/`0 RWX`, `codegen_arm64.sapp` `CSEL`/`CBZ`/`CBNZ`/inverted loops/Linux ELF64 & macOS Mach-O `0 RWX`, `codegen_sub32.sapp` inverted loops & peepholes across all 7 targets/`0 RWX`, `codegen_wasm.sapp` `select`/`i64.rotl`/LICM/bottom-tested loops — `5.27×` vs V8 JS); **Stage-3 Engine Overhaul**: x64 JIT `OP_MOD`/OSR, lazy `PbStr` hashing, Builtin IC, zero-alloc JSON, lazy OpenCL `hpc_gemm`, branchless AVX2+FMA `bitnet_matvec` & `f64buf_*`, streaming `SHA-NI` SHA-256, Multi-Core Resource Governor & Parallel Map-Reduce/HNSW. | `stdlib/native/codegen_x64.sapp`, `stdlib/native/codegen_pe64.sapp`, `stdlib/native/codegen_arm64.sapp`, `stdlib/native/codegen_sub32.sapp`, `stdlib/codegen_wasm.sapp`, `stdlib/devtools/sovereign_pure_runtime.sapp`, `stdlib/core/sovereign_multicore_resource_governor.sapp`, `stdlib/runtime/sovereign_parallel_stream_engine.sapp`, `stdlib/perf/sovereign_hw_peak_engine.sapp` |
| **Security, Anti-TOCTOU, CWE Hardening, Real-Time Shield AV, Sandbox & PQC** | **All 5 `PB-NooGraph` Anti-TOCTOU Laws + Total-Sweep Certifier + 5-Axis Dominance Gate + 6-Class CWE Hardening Auditor + All-10-Backend Strict `W^X` Router + Telemetry Auditor** (`CWE-20`, `CWE-190`, `CWE-208`, `CWE-226`, `CWE-362`, `CWE-693`, `CWE-787`; Immutable Snapshot Lease + Spectre Clamping, Atomic Epoch `PB-Fabric` & Cross-OS Resource Governor, Strict `W^X` 0-RWX Dispatch across Linux/Windows/macOS/Sub-32, Static `Secret<T>` + Monotonic Sticky Taint & In-Place Zeroize, Monotonic Differential Zero-Loss Gate), **Hardened VM/JIT/Sandbox** (multi-bit capability masks, Ed25519 manifest binding, CLI sandbox lock, Micro-VM bounds, HTTP CRLF/redirect guard, `comptime` budget), **Real-Time OS Shield AV** (`/proc` + 5-layer disk scanner + SHA-256 Quarantine Vault + Multi-Sensor HW RAPL/Battery Power Probe), **4 Guardrail Profiles** + Scoped TTL/SHA-256 Audited Lab Overrides, `TLS 1.3` + `X25519MLKEM768` (`ML-KEM-768`) & `Ed25519`. | `stdlib/compiler/pb_noograph_security_fabric.sapp`, `stdlib/security/sovereign_realtime_shield_av.sapp`, `stdlib/security/sovereign_human_guardrails.sapp`, `stdlib/security/sovereign_zero_trust_kit.sapp`, `stdlib/pqc_mlkem768.sapp`, `stdlib/tls.sapp` |
| **DataFrames, Read-Only SQL-Lite & Formats** | **Columnar DataFrame + Fail-Closed Read-Only SQL-Lite Engine** (RFC-4180 CSV, GFM tables, $O(N+M)$ hash-joins, `GROUP BY`/`ORDER BY`/`LIMIT`, blocking SQLi/DDL/multi-stmt), Universal TOML/YAML/INI/Markdown/XML Codecs (XXE-safe), **64-Lang / 28-Script / 12-Modality Synthetic Data Generator** & Dataset Pipeline. | `stdlib/data/sovereign_dataframe_sql_engine.sapp`, `stdlib/data/sovereign_synthetic_data_generator.sapp`, `stdlib/formats/sovereign_formats_codec.sapp`, `stdlib/data/sovereign_dataset_pipeline.sapp` |
| **AI, BitNet PBW v1/v2, Compression & Sharded RAG** | **PBW2 BitNet Checkpoint Loader (`mul=0`, 2-bit ternary `16×`, SHA-256 tamper rejection)**, **Noophyon PBW v1 Tensor Store + 64D Matryoshka + 3:1 Hybrid DeltaNet/MLA Micro-LLM**, **PBW v2 `PBZ2` On-the-Fly Compression + Adaptive N-ary/ND + Smart Model Gate + Anti-Tamper RAPL**, **16-Shard Instant Cold-Start Bilingual BM25/RRF RAG**, Probabilistic Bayes/Markov LM. | `stdlib/ai/sovereign_bitnet_checkpoint_loader.sapp`, `stdlib/ai/sovereign_noophyon_pbw_v8.sapp`, `stdlib/ai/sovereign_pbw_v2_nary_compress.sapp`, `stdlib/search/sovereign_bm25_rag_index.sapp`, `stdlib/ai/sovereign_probabilistic_bayes.sapp` |
| **Embedded Omni-Polyglot v4** | `156` canonical language families (`519` IDs), **`92` zero-subprocess Pure-`PBLang` native engines** (Forth, Prolog, Mustache/Handlebars, SemVer, Markdown Query, Calc/HTTP/URL DSL, Python, JS/TS, C/Rust/Go/Zig, Lua, Ruby, AWK, R, Julia, Elixir, Perl, Clojure, SQL, JQ, INI/DotEnv, Regex/Glob, Cron, BitNet DSL) + **31-language Transpiler-to-Pure-`PBLang`**. | `stdlib/polyglot.sapp`, `stdlib/polyglot_universal.sapp` |
| **Networking, IPv4/CIDR, Web/API & Databases** | Native `HTTP/1.1` / `HTTP/2` / `HTTP/3` (`QUIC`, `DoH`/`DoQ`), Offline IPv4/CIDR Calculator & Splitter, IMDS Classifier, HTTP Smuggling (`CL.CL`/`CL.TE`) Guard, 5-Field Cron & JSONL/CLF/Syslog Log Parser, Fail-Closed URL parser, `:param` HTTP router, A+ security headers, sovereign ACID `PBDB`, PostgreSQL/MSSQL/MySQL drivers. | `stdlib/net/sovereign_net_cidr_dns_kit.sapp`, `stdlib/net/sovereign_web_api_kit.sapp`, `stdlib/net/http2_http3_adaptive.sapp`, `stdlib/db/sovereign_unified_db.sapp` |
| **Mathematics, Landmark `PBMathlib 507/507` Lean-4.36-Class Prover, Science & Quantum (`Q0 → Q3`)** | **Landmark 0-Import `PBMathlib 507/507` Lean-4.36-Class Automated Theorem Prover & Proof-Carrying IR Engine (`sovereign_lean_auto_tactics.sapp` + `tools/pbprove.sapp`)**: `tac_verify_base64_len` (RFC-4648 exact output buffer length & CWE-787 freedom), `tac_verify_cosine_cauchy` (Cauchy-Schwarz unit-interval `dot^2 <= na*nb` concrete `omega` & 2D/3D symbolic SOS `nlinarith`), `tac_verify_harley_seal_popcnt` (AVX2 Harley-Seal 256B CSA block + tail partition & CWE-125-free `0 <= bits <= 8*n`), `tac_verify_myers_dp`, `tac_verify_worksteal_partition`, `tac_verify_softmax_simplex`, `tac_verify_size_monotonic`, `tac_verify_bitop_bounds`, `tac_verify_csr_bounds`, `tac_verify_unroll_equiv`, `tac_verify_simd_lane_bounds`, `tac_abbrev_ring`, `tac_polyrith`, `tac_decide_range`, `tac_verify_cost_monotonic`, `tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `tac_contrapose`, `tac_exfalso`, `tac_congr`, `tac_calc`, `tac_by_cases`, `tac_induction_poly`, `tac_grind`, `grind_lint`, `tac_ring`, `tac_field_simp`, `tac_omega`, `tac_linarith`, `tac_nlinarith`, `tac_simp`/`tac_simp_query`, `tac_norm_num`, `tac_tauto`, `tac_decide`, `verify_termination`, `verify_algebraic_laws` (**`507` verified CIC + auto theorems, `0 sorry`**); Complete `MSC2020` symbolic CAS (`90K+` LOC), `CAD` & `CIC` proof kernel, CODATA Physics/SI Units/Chemistry, statevector/Clifford/QEC quantum simulation, `OpenQASM 3.0`, and `Cirq`/`Qiskit` bridges. | `stdlib/math/sovereign_lean_auto_tactics.sapp`, `stdlib/math/lean_cic_prover.sapp`, `tools/pbprove.sapp`, `stdlib/mathematics.sapp`, `stdlib/science/sovereign_physics_units_chem.sapp`, `stdlib/quantum_computing.sapp`, `stdlib/quantum/reversible_qmorph_compiler.sapp` |
| **Isolated Testing, Profiler, DocGen, JSON Schema & DevTools** | **Universal Smart & Isolated Test Runner (`sovereign_isolated_test_runner.sapp`, `tools/pbtest_isolated.sapp`, `pbflow test`: least-privilege auto-sandbox, headless `DISPLAY` isolation, auto-cleaned per-test `TMPDIR`, `--changed`, `--workers N`, post-run hygiene audit)**, Micro-Profiler (`p50`/`p95`/`p99` + regression compare), Static `.sapp` API DocGen & Recursive Fail-Closed JSON Schema Validator, Non-Blocking SSOT Advisor (`sovereign_ssot_advisor.sapp`), Reuse & Dependency Auditor (`tools/pbreuse_audit.sapp`), Sovereign Test Suite, `pblang check`, `lint`, `fmt`, `test --coverage`, `fuzz`, `doctor --json`, `lsp` (JSON-RPC 2.0), VS Code Extension (`v6.5.0`), and emulated release verifier. | `stdlib/testing/sovereign_isolated_test_runner.sapp`, `tools/pbtest_isolated.sapp`, `stdlib/devtools/sovereign_profiler_docgen_suite.sapp`, `stdlib/devtools/sovereign_ssot_advisor.sapp`, `stdlib/testing/sovereign_test_suite.sapp`, `stdlib/static_checker.sapp`, `tools/pbreuse_audit.sapp`, `tools/verify_universal_release_emulated.sapp`, `stdlib/devtools/workspace_lsp_v42.sapp` |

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
- **[`docs/IDEAS_AND_FUTURE_ROADMAP.md`](docs/IDEAS_AND_FUTURE_ROADMAP.md)** — Unimplemented ideas, long-term compiler/hardware research goals, and future roadmap (kept strictly separate from verified `v6.6.0` capabilities)
- **[`SECURITY.md`](SECURITY.md)** — Security model, sandboxing, and supported versions
- **[`CHANGELOG.md`](CHANGELOG.md)** — Full version-by-version release history

---

## License & Attribution

Licensed under **Apache-2.0** (see [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE)).  
Created by **Panagiotis (Panos) Biazis ([@PanosBiazis](https://github.com/PanosBiazis))**.
