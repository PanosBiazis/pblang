<div align="center">

<img src="assets/brand/icon.svg" width="96" height="96" alt="PBLang icon" />

# PBLang `6.0.0`

**Self-Hosting, Zero-Dependency Universal Programming Language (`.sapp`) — `PB-NooGraph` Era**  
*One clean language from `8-bit` MCUs and bare-metal `Ring-0` OS kernels to Desktop, Mobile, Web, AI & Quantum (`Q0 → Q3`).*

[![Release](https://img.shields.io/badge/release-v6.0.0-0A84FF?style=for-the-badge)](https://github.com/PanosBiazis/pblang/releases/tag/v6.0.0)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache_2.0_%2B_NOTICE-2EA043?style=for-the-badge)](LICENSE)
[![Cheat Sheet](https://img.shields.io/badge/Cheat_Sheet-Humans_%26_LLMs-10B981?style=for-the-badge)](CHEATSHEET.md)
[![Targets](https://img.shields.io/badge/Targets-64%2F32%2F16%2F8--bit_%7C_BSD_%7C_Mobile_%7C_WASM_%7C_Ring--0-8A2BE2?style=for-the-badge)](#universal-target-matrix)
[![Security](https://img.shields.io/badge/Security-Anti--TOCTOU_%2B_TLS_1.3_%2B_ML--KEM--768-00C7B7?style=for-the-badge)](SECURITY.md)

[Quick Start](#quick-start) · [Cheat Sheet (Humans & LLMs)](CHEATSHEET.md) · [Decoupled Reuse Guide](docs/DECOUPLED_REUSE_AND_DEPENDENCY_GUIDE.md) · [Core Capabilities](#core-capabilities) · [Universal Targets](#universal-target-matrix) · [Examples](examples) · [Documentation](docs/README.md) · [Security](SECURITY.md) · [Changelog](CHANGELOG.md)

</div>

---

## Overview

Created and architected by **Panagiotis (Panos) Biazis ([@PanosBiazis](https://github.com/PanosBiazis))**, **PBLang `6.0.0` (`PB-NooGraph`)** is a sovereign, self-hosting programming language and runtime designed for clarity, post-LLVM equality-saturation optimization, anti-TOCTOU hybrid static+dynamic security, decoupled reuse, formal mathematical verification, visual beauty, hardware-near-peak speed, friendly non-intrusive security & privacy (including scoped, time-bounded, SHA-256 audited overrides for authorized Blue/Red-Team security labs without ambient vulnerabilities), and extreme portability—with **zero Rust, Python, or Node.js runtime prerequisites**.

Write `.sapp` once and optimize globally with **`PB-NooGraph v6.0.0`** (`stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`, `tools/pbnoograph.sapp`: Equality Saturation E-Graph Optimizer + Hardware-Aware Monotonic Cost Extractor across `x64_avx2_peak`/`x64_eco_6w`/`arm64_neon`/`mcu_size`, Zero-Allocation Stream/Loop Deforestation Fusion with `0 B` intermediate RAM, and **All 5 Anti-TOCTOU Security & `PB-Fabric` Laws**), formally verify theorems and compiler proof-carrying IR obligations with the **0-Import `PBMathlib 257+` Lean-4.36-Class Automated Theorem Prover** (`stdlib/math/sovereign_lean_auto_tactics.sapp` + `tools/pbprove.sapp`: `tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `grind`/`#grind_lint`, `ring`, `field_simp`, `omega`, `linarith`, `nlinarith`, `simp?`, `norm_num`, `tauto`, `decide`, `261` verified theorems, `0 sorry`), emit zero-libc static x86-64 ELF64 executables with **Stage-4 `v6.0.0` Multi-Statement Leaf Auto-Inlining, Local Constant Propagation, Compile-Time FP64 Constant Folding/LICM & 5 New 0-Libc AVX2/Hardware Intrinsics (`s4_bytes_sobel3x3`, `s4_f64_layernorm_relu`, `s4_i64_groupby_sum`, `s4_i64_radix_sort32`, `s4_bytes_find_u8`)** alongside Granlund-Montgomery Magic-Multiplier `/` & `%`, Hardware 32-bit `rol`/`ror`, SIB `disp8`, Branchless `min3`/`max3` `CMOV`, 256-bit AVX2+FMA / SSE4.2 CRC32C / Stencil5 / FFT & Zero-Libc Linux `clone`+`futex` Multi-Core Intrinsics (`stdlib/native/codegen_x64.sapp`, `6.0.0-stage4-pure`), or cross-compile directly via `pblang build` and `tools/pbc.sapp` across every computing tier.

---

## Quick Start

Download a standalone `pblang` executable from [GitHub Releases](https://github.com/PanosBiazis/pblang/releases/latest) (no Rust or external toolchain required):

```bash
# 1. Verify installation & inspect hardware/SIMD capabilities (100% Pure-PBLang tools/pbdoctor.sapp)
pblang --version
pblang doctor --json

# 2. Run PB-NooGraph (E-Graph, Live 0-B Fusion & 5-Law Anti-TOCTOU Audit), PBMathlib 257+ prover, isolated tests, reuse audit, or peak bench
pblang -e 'println("Hello from PBLang 6.0.0 — PB-NooGraph!");'
pblang run --allow-all tools/pbnoograph.sapp -- demo --json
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

Pure-`PBLang` compiler driver (`tools/pbc.sapp`), **`PB-NooGraph v6.0.0`** E-Graph/Deforestation/Anti-TOCTOU engine & CLI (`stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`, `tools/pbnoograph.sapp`), pure CLI tools (`61` tools including `tools/pbnoograph.sapp`, `tools/pbprove.sapp`, `tools/pbtest_isolated.sapp`, `tools/pbdoctor.sapp`, `tools/pblint.sapp`, `tools/pbreuse_audit.sapp`, `tools/pbbench.sapp`, `tools/pbflow.sapp`, `tools/pbdesign.sapp`, `tools/pbperf.sapp`), 0-import `PBMathlib 257+` Lean-4.36-class automated theorem prover & proof-carrying IR engine (`stdlib/math/sovereign_lean_auto_tactics.sapp`, `261` verified theorems, `0 sorry`), Universal Smart & Isolated Test Runner (`stdlib/testing/sovereign_isolated_test_runner.sapp`), Stage-4 Zero-C self-hosted runtime (`stdlib/devtools/sovereign_pure_runtime.sapp`, `6.0.0-stage4-pure`), 3-Tier Sovereign Engine Contracts (`stdlib/core/sovereign_engine_contracts.sapp`), built-in emulated release verifier (`tools/verify_universal_release_emulated.sapp`), and universal cross-bundler (`tools/build_universal_devices.sapp`) are all included.

---

## 60-Second Cheat Sheet (Humans & LLMs)

> Full single-page reference with built-ins, **`PB-NooGraph v6.0.0` (E-Graph Saturation, 0-B Deforestation Fusion & All 5 Anti-TOCTOU Security Laws)**, decoupled reuse tiers, honest dependency truth table, Stage-4 `v6.0.0` Multi-Statement Leaf Auto-Inlining, Local Constant Propagation, FP64 LICM & 0-Libc AVX2 Intrinsics (`s4_bytes_sobel3x3`, `s4_f64_layernorm_relu`, `s4_i64_groupby_sum`, `s4_i64_radix_sort32`, `s4_bytes_find_u8`, plus Magic-Div, `rol`/`ror`, CRC32C, Stencil5, FFT & `clone`+`futex` Multi-Core), `PBMathlib 257+` (`tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`), and LLM pitfall guards: **[`CHEATSHEET.md`](CHEATSHEET.md)**

```pblang
// 1. Variables, arrays & maps (maps ALWAYS use map{ ... }!)
let name = str_replace("PBLang-6.0", "-", " ");
let nums = [1, 2, 3];
push(nums, 4);
let cfg = map{ host: "127.0.0.1", port: 8080, tls: true };

// 2. Native ergonomic helpers & word-based boolean operators (and / or / not)
let port = map_get(cfg, "port", 443);
let clipped = num_clamp(port, 1024, 65535);

// 3. Zero-import Leaf Micro-Kernels, PB-NooGraph, 3-Tier Sovereign Contracts & Prelude
let NG   = import("stdlib:compiler/pb_noograph_core.sapp");
let SEC  = import("stdlib:compiler/pb_noograph_security_fabric.sapp");
let EC   = import("stdlib:core/sovereign_engine_contracts.sapp");
let BC   = import("stdlib:core/binary_codec.sapp");
let Easy = import("stdlib:easy.sapp");
let Pre  = import("stdlib:prelude.sapp");
let safe = EC.fault_contain(fn() { return try fs_read("data.txt") catch "fallback"; }, "fallback");
let toctou = SEC.ng_audit_all_toctou_laws();
if map_has(cfg, "tls") and safe["ok"] and toctou["all_passed"] {
    println(name + " [" + NG.NOOGRAPH_VERSION + "] -> " + Pre.fmt_bytes(clipped) + " | " + Easy.easy_bar(0.85, 16) + " | hex=" + BC.bytes_to_hex([202, 254]));
}
```

**Top 4 LLM / Human Rules:** Use `map{ ... }` for maps (never bare `{}`), use `and`/`or`/`not` (never `&&`/`||`/`!`), always import stdlib modules via canonical `import("stdlib:...")`, and verify with `pblang check <file.sapp>` & `pblang lint <file.sapp>`.

---

## Core Capabilities

| Domain | Highlights | Key Stdlib Modules |
| :--- | :--- | :--- |
| **`PB-NooGraph v6.0.0` Post-LLVM E-Graph Optimizer, 0-B Fusion & 5 Anti-TOCTOU Laws** | **0-Import Equality Saturation E-Graph + Hardware Cost Extractor** (`x64_avx2_peak`, `x64_eco_6w`, `arm64_neon`, `mcu_size`; `x*3 -> lea3`, `x*8 -> shl`, `a*b+c -> avx2_fma`, `rol32`, `magic_div`, strict monotonic `best_cost <= orig_cost`), **Zero-Allocation Stream/Loop Deforestation Fusion** (`ng_fuse_pipeline`: `0 B` intermediate RAM, live 0-libc Stage-4 ELF execution with exact parity), and **All 5 Anti-TOCTOU Hybrid Static+Dynamic Security & `PB-Fabric` Laws** (Law #1 Immutable Snapshot Lease + Spectre Clamping, Law #2 Atomic Epoch-Bound `PB-Fabric` Fail-Closed Router, Law #3 Strict `W^X` Sealed Multi-ISA Dispatch with `0` RWX pages, Law #4 Static `Secret<T>` IR Auditor + Dynamic Monotonic Sticky Taint, Law #5 Monotonic Differential Zero-Loss Gate) + `tools/pbnoograph.sapp`. | `stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`, `tools/pbnoograph.sapp` |
| **3-Tier Sovereign Contracts, Decoupled Leaf Micro-Kernels & Human-First Flow** | **8 Zero-Import Leaf Micro-Kernels** (`pb_noograph_core`, `pb_noograph_security_fabric`, `sovereign_engine_contracts`, `sovereign_isolated_test_runner`, `sovereign_lean_auto_tactics`, `binary_codec`, `text_primitives`, `cli_common`) + `civil_date` & **Non-Blocking SSOT Advisor** (`sovereign_ssot_advisor`), blast-radius `fault_contain` + fail-closed `dual_mode_exec` differential verifier + 4-rule `contract_verify_engine`, `475+` native builtins, 1-import `stdlib/easy.sapp`, **DateTime/TZ/IANA/Base32/Base64URL/Base58/Glob Codec Kit**, Prelude, **Cross-OS/BSD/Device Adapter**, `tools/pbreuse_audit.sapp`, `pblang lint` & `doctor --json`. | `stdlib/core/sovereign_engine_contracts.sapp`, `stdlib/testing/sovereign_isolated_test_runner.sapp`, `stdlib/math/sovereign_lean_auto_tactics.sapp`, `stdlib/devtools/sovereign_ssot_advisor.sapp`, `stdlib/core/binary_codec.sapp`, `stdlib/core/text_primitives.sapp`, `stdlib/core/cli_common.sapp`, `stdlib/easy.sapp`, `stdlib/core/sovereign_datetime_tz_codec_kit.sapp`, `stdlib/prelude.sapp`, `stdlib/os/universal_device_adapter.sapp` |
| **Visual Beauty, Design System & Adaptive UI** | **10 curated flagship themes** (all exceeding WCAG 2.1 AAA contrast), automatic WCAG contrast guardian, physics easing + damped spring motion engine, zero-overlap responsive layout solver (`watch 240×240` → `4K`), **3-target renderer** (Unicode TUI, self-contained zero-CDN XSS-safe glass HTML5+CSS, native Framebuffer DrawList), `.pbicon` Icon Kit & `tools/pbdesign.sapp`. | `stdlib/ui/sovereign_design_system.sapp`, `stdlib/ui/sovereign_icon_theme_kit.sapp`, `tools/pbdesign.sapp` |
| **Extreme Performance: Stage-4 `v6.0.0` Super-Passes, AVX2/Sobel/LayerNorm/Radix/Find & Stage-3 JIT/SIMD** | **100% Pure-`PBLang` (`0` C LOC changed in `v6.0.0`) Stage-4 `v6.0.0` Multi-Statement Leaf Function Auto-Inlining, Local Constant Propagation, Compile-Time FP64 Constant Folding/LICM & 5 New 0-Libc AVX2/Hardware Intrinsics (`s4_bytes_sobel3x3`, `s4_f64_layernorm_relu`, `s4_i64_groupby_sum` with anti-TOCTOU OOB guard, `s4_i64_radix_sort32`, `s4_bytes_find_u8`)** plus Granlund-Montgomery Magic-Multiplier `/` & `%`, Hardware 32-bit `rol`/`ror`, SIB `disp8`, Branchless `min3`/`max3` `CMOV`, AVX2+FMA / SSE4.2 CRC32C / Stencil5 / FFT & Zero-Libc Linux `clone`+`futex` Multi-Core Intrinsics (`s4_bytes_fill/fill_linear/fill_lut4/crc32_ieee/crc32c`, `s4_f64_stencil5/fft_stage`, `s4_nproc`, `s4_parallel_gemm`, `s4_parallel_for`, `s4_f64_dot/sum/axpy/gemm/transpose/matvec`, `s4_bytes_count/xor`, `s4_i64_popcnt/ctz/clz`), 8–9 GPR Allocator, TCO, Leaf XMM-Pinning (`xmm8..xmm15`), Safe Overflow Mode (`set_overflow_check(true)`) & 0-Libc Native Heap Buffers (`codegen_x64.sapp`, `6.0.0-stage4-pure`); **Stage-3 Engine Overhaul**: x64 JIT `OP_MOD`/OSR, lazy `PbStr` hashing, Builtin IC, zero-alloc JSON, lazy OpenCL `hpc_gemm`, branchless AVX2+FMA `bitnet_matvec` & `f64buf_*`, streaming `SHA-NI` SHA-256, Multi-Core Resource Governor & Parallel Map-Reduce/HNSW. | `stdlib/native/codegen_x64.sapp`, `stdlib/devtools/sovereign_pure_runtime.sapp`, `stdlib/core/sovereign_multicore_resource_governor.sapp`, `stdlib/runtime/sovereign_parallel_stream_engine.sapp`, `stdlib/perf/sovereign_hw_peak_engine.sapp`, `stdlib/algorithms/sovereign_graph_algo_kit.sapp` |
| **Security, Anti-TOCTOU, Real-Time Shield AV, Sandbox & PQC** | **All 5 `PB-NooGraph` Anti-TOCTOU Laws** (Immutable Snapshot Lease + Spectre Clamping, Atomic Epoch `PB-Fabric`, Strict `W^X` 0-RWX Dispatch, Static `Secret<T>` + Monotonic Sticky Taint, Monotonic Differential Zero-Loss Gate), **Hardened VM/JIT/Sandbox** (multi-bit capability masks, Ed25519 manifest binding, CLI sandbox lock, Micro-VM bounds, HTTP CRLF/redirect guard, `comptime` budget), **Real-Time OS Shield AV** (`/proc` + 5-layer disk scanner + SHA-256 Quarantine Vault + Multi-Sensor HW RAPL/Battery Power Probe), **4 Guardrail Profiles** + Scoped TTL/SHA-256 Audited Lab Overrides, `TLS 1.3` + `X25519MLKEM768` (`ML-KEM-768`) & `Ed25519`. | `stdlib/compiler/pb_noograph_security_fabric.sapp`, `stdlib/security/sovereign_realtime_shield_av.sapp`, `stdlib/security/sovereign_human_guardrails.sapp`, `stdlib/security/sovereign_zero_trust_kit.sapp`, `stdlib/pqc_mlkem768.sapp`, `stdlib/tls.sapp` |
| **DataFrames, Read-Only SQL-Lite & Formats** | **Columnar DataFrame + Fail-Closed Read-Only SQL-Lite Engine** (RFC-4180 CSV, GFM tables, $O(N+M)$ hash-joins, `GROUP BY`/`ORDER BY`/`LIMIT`, blocking SQLi/DDL/multi-stmt), Universal TOML/YAML/INI/Markdown/XML Codecs (XXE-safe), **64-Lang / 28-Script / 12-Modality Synthetic Data Generator** & Dataset Pipeline. | `stdlib/data/sovereign_dataframe_sql_engine.sapp`, `stdlib/data/sovereign_synthetic_data_generator.sapp`, `stdlib/formats/sovereign_formats_codec.sapp`, `stdlib/data/sovereign_dataset_pipeline.sapp` |
| **AI, BitNet PBW v1/v2, Compression & Sharded RAG** | **PBW2 BitNet Checkpoint Loader (`mul=0`, 2-bit ternary `16×`, SHA-256 tamper rejection)**, **Noophyon PBW v1 Tensor Store + 64D Matryoshka + 3:1 Hybrid DeltaNet/MLA Micro-LLM**, **PBW v2 `PBZ2` On-the-Fly Compression + Adaptive N-ary/ND + Smart Model Gate + Anti-Tamper RAPL**, **16-Shard Instant Cold-Start Bilingual BM25/RRF RAG**, Probabilistic Bayes/Markov LM. | `stdlib/ai/sovereign_bitnet_checkpoint_loader.sapp`, `stdlib/ai/sovereign_noophyon_pbw_v8.sapp`, `stdlib/ai/sovereign_pbw_v2_nary_compress.sapp`, `stdlib/search/sovereign_bm25_rag_index.sapp`, `stdlib/ai/sovereign_probabilistic_bayes.sapp` |
| **Embedded Omni-Polyglot v4** | `156` canonical language families (`519` IDs), **`92` zero-subprocess Pure-`PBLang` native engines** (Forth, Prolog, Mustache/Handlebars, SemVer, Markdown Query, Calc/HTTP/URL DSL, Python, JS/TS, C/Rust/Go/Zig, Lua, Ruby, AWK, R, Julia, Elixir, Perl, Clojure, SQL, JQ, INI/DotEnv, Regex/Glob, Cron, BitNet DSL) + **31-language Transpiler-to-Pure-`PBLang`**. | `stdlib/polyglot.sapp`, `stdlib/polyglot_universal.sapp` |
| **Networking, IPv4/CIDR, Web/API & Databases** | Native `HTTP/1.1` / `HTTP/2` / `HTTP/3` (`QUIC`, `DoH`/`DoQ`), Offline IPv4/CIDR Calculator & Splitter, IMDS Classifier, HTTP Smuggling (`CL.CL`/`CL.TE`) Guard, 5-Field Cron & JSONL/CLF/Syslog Log Parser, Fail-Closed URL parser, `:param` HTTP router, A+ security headers, sovereign ACID `PBDB`, PostgreSQL/MSSQL/MySQL drivers. | `stdlib/net/sovereign_net_cidr_dns_kit.sapp`, `stdlib/net/sovereign_web_api_kit.sapp`, `stdlib/net/http2_http3_adaptive.sapp`, `stdlib/db/sovereign_unified_db.sapp` |
| **Mathematics, `PBMathlib 257+` Lean-4.36-Class Prover, Science & Quantum (`Q0 → Q3`)** | **0-Import `PBMathlib 257+` Lean-4.36-Class Automated Theorem Prover & Proof-Carrying IR Engine (`sovereign_lean_auto_tactics.sapp` + `tools/pbprove.sapp`)**: `tac_push_neg` (verified De Morgan / quantifier / order negation pushing), `tac_linear_combination` (exact polynomial ideal membership witnesses via `tac_ring`), `tac_proof_carry_ir` (`bounds` elision, `disjoint` vectorization & `rewrite` soundness certificates for `PB-NooGraph`), `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `tac_contrapose`, `tac_exfalso`, `tac_congr`, `tac_calc`, `tac_by_cases`, `tac_induction_poly`, `tac_grind`, `grind_lint`, `tac_ring`, `tac_field_simp`, `tac_omega`, `tac_linarith`, `tac_nlinarith`, `tac_simp`/`tac_simp_query`, `tac_norm_num`, `tac_tauto`, `tac_decide`, `verify_termination`, `verify_algebraic_laws` (`261` verified CIC + auto theorems, `0 sorry`); Complete `MSC2020` symbolic CAS (`90K+` LOC), `CAD` & `CIC` proof kernel, CODATA Physics/SI Units/Chemistry, statevector/Clifford/QEC quantum simulation, `OpenQASM 3.0`, and `Cirq`/`Qiskit` bridges. | `stdlib/math/sovereign_lean_auto_tactics.sapp`, `stdlib/math/lean_cic_prover.sapp`, `tools/pbprove.sapp`, `stdlib/mathematics.sapp`, `stdlib/science/sovereign_physics_units_chem.sapp`, `stdlib/quantum_computing.sapp`, `stdlib/quantum/reversible_qmorph_compiler.sapp` |
| **Isolated Testing, Profiler, DocGen, JSON Schema & DevTools** | **Universal Smart & Isolated Test Runner (`sovereign_isolated_test_runner.sapp`, `tools/pbtest_isolated.sapp`, `pbflow test`: least-privilege auto-sandbox, headless `DISPLAY` isolation, auto-cleaned per-test `TMPDIR`, `--changed`, `--workers N`, post-run hygiene audit)**, Micro-Profiler (`p50`/`p95`/`p99` + regression compare), Static `.sapp` API DocGen & Recursive Fail-Closed JSON Schema Validator, Non-Blocking SSOT Advisor (`sovereign_ssot_advisor.sapp`), Reuse & Dependency Auditor (`tools/pbreuse_audit.sapp`), Sovereign Test Suite, `pblang check`, `lint`, `fmt`, `test --coverage`, `fuzz`, `doctor --json`, `lsp` (JSON-RPC 2.0), VS Code Extension (`v6.0.0`), and emulated release verifier. | `stdlib/testing/sovereign_isolated_test_runner.sapp`, `tools/pbtest_isolated.sapp`, `stdlib/devtools/sovereign_profiler_docgen_suite.sapp`, `stdlib/devtools/sovereign_ssot_advisor.sapp`, `stdlib/testing/sovereign_test_suite.sapp`, `stdlib/static_checker.sapp`, `tools/pbreuse_audit.sapp`, `tools/verify_universal_release_emulated.sapp`, `stdlib/devtools/workspace_lsp_v42.sapp` |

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
