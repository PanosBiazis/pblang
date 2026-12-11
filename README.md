<div align="center">

<img src="assets/brand/icon.svg" width="96" height="96" alt="PBLang icon" />

# PBLang `5.18.0`

**Self-Hosting, Zero-Dependency Universal Programming Language (`.sapp`)**  
*One clean language from `8-bit` MCUs and bare-metal `Ring-0` OS kernels to Desktop, Mobile, Web, AI & Quantum (`Q0 → Q3`).*

[![Release](https://img.shields.io/badge/release-v5.18.0-0A84FF?style=for-the-badge)](https://github.com/PanosBiazis/pblang/releases/tag/v5.18.0)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache_2.0_%2B_NOTICE-2EA043?style=for-the-badge)](LICENSE)
[![Cheat Sheet](https://img.shields.io/badge/Cheat_Sheet-Humans_%26_LLMs-10B981?style=for-the-badge)](CHEATSHEET.md)
[![Targets](https://img.shields.io/badge/Targets-64%2F32%2F16%2F8--bit_%7C_Mobile_%7C_WASM_%7C_Ring--0-8A2BE2?style=for-the-badge)](#universal-target-matrix)
[![Security](https://img.shields.io/badge/Security-TLS_1.3_%2B_ML--KEM--768_%2B_Sandbox-00C7B7?style=for-the-badge)](SECURITY.md)

[Quick Start](#quick-start) · [Cheat Sheet (Humans & LLMs)](CHEATSHEET.md) · [Core Capabilities](#core-capabilities) · [Universal Targets](#universal-target-matrix) · [Examples](examples) · [Documentation](docs/README.md) · [Security](SECURITY.md) · [Changelog](CHANGELOG.md)

</div>

---

## Overview

Created and architected by **Panagiotis (Panos) Biazis ([@PanosBiazis](https://github.com/PanosBiazis))**, **PBLang** is a sovereign, self-hosting programming language and runtime designed for clarity, visual beauty, hardware-near-peak speed, friendly non-intrusive security & privacy (including scoped, time-bounded, SHA-256 audited overrides for authorized Blue/Red-Team security labs without ambient vulnerabilities), and extreme portability—with **zero Rust, Python, or Node.js runtime prerequisites**.

Write `.sapp` once and run it on the native VM/JIT, compile it ahead-of-time (`--aot-native`) to standalone binaries, or cross-compile directly via `pblang build` and `tools/pbc.sapp` across every computing tier.

---

## Quick Start

Download a standalone `pblang` executable from [GitHub Releases](https://github.com/PanosBiazis/pblang/releases/latest) (no Rust or external toolchain required):

```bash
# 1. Verify installation & inspect hardware/SIMD capabilities (100% Pure-PBLang tools/pbdoctor.sapp)
pblang --version
pblang doctor --json

# 2. Run inline, launch the human-first flow guide, scoped override demo, theme studio, or peak speed bench
pblang -e 'println("Hello from PBLang 5.18.0!");'
pblang run tools/pbflow.sapp -- guide
pblang run tools/pbflow.sapp -- override-demo --json
pblang run tools/pbdesign.sapp -- preview obsidian_glass --mode tui
pblang run tools/pbperf.sapp -- bench --quick

# 3. Type-check, lint, run, test, or compile a .sapp program
pblang check app.sapp
pblang lint app.sapp
pblang run app.sapp --sandbox
pblang test tests/
pblang build app.sapp -o app --aot-native
```

Pure-`PBLang` compiler driver (`tools/pbc.sapp`), pure CLI tools (`tools/pbdoctor.sapp`, `tools/pblint.sapp`, `tools/pbbench.sapp`, `tools/pbflow.sapp`, `tools/pbdesign.sapp`, `tools/pbperf.sapp`), Stage-4 Zero-C self-hosted runtime (`stdlib/devtools/sovereign_pure_runtime.sapp`), built-in emulated release verifier (`tools/verify_universal_release_emulated.sapp`), and universal cross-bundler (`tools/build_universal_devices.sapp`) are all included.

---

## 60-Second Cheat Sheet (Humans & LLMs)

> Full single-page reference with built-ins, FFI, stdlib map, and LLM pitfall guards: **[`CHEATSHEET.md`](CHEATSHEET.md)**

```pblang
// 1. Variables, arrays & maps (maps ALWAYS use map{ ... }!)
let name = str_replace("PBLang-5.15", "-", " ");
let nums = [1, 2, 3];
push(nums, 4);
let cfg = map{ host: "127.0.0.1", port: 8080, tls: true };

// 2. Native ergonomic helpers & word-based boolean operators (and / or / not)
let port = map_get(cfg, "port", 443);
let clipped = num_clamp(port, 1024, 65535);

// 3. Human-First stdlib/easy, Sovereign Visual Design System & Friendly Guardrails
let Easy = import("stdlib:easy.sapp");
let Pre = import("stdlib:prelude.sapp");
let Uda = import("stdlib:os/universal_device_adapter.sapp");
let text = try fs_read("data.txt") catch "fallback";
if map_has(cfg, "tls") and not (len(text) == 0) {
    println(name + " [" + Uda.uda_detect_os()["os_family"] + "] -> " + Pre.fmt_bytes(clipped) + " | " + Easy.easy_bar(0.85, 16));
}
```

**Top 4 LLM / Human Rules:** Use `map{ ... }` for maps (never bare `{}`), use `and`/`or`/`not` (never `&&`/`||`/`!`), avoid reserved keyword `pub` as a variable name, and always verify with `pblang check <file.sapp>` (or `pblang lint`).

---

## Core Capabilities

| Domain | Highlights | Key Stdlib Modules |
| :--- | :--- | :--- |
| **Human-First Flow, Ergonomics & Universal OS** | `475+` native builtins, 1-import `stdlib/easy.sapp` (JSON/CSV/config, bilingual EN+EL BM25 search, units, PII redactor, Unicode cards/tables/bars, bilingual error guidance), `tools/pbflow.sapp` (`guide`/`new`/`lab_audit`/`override-demo`/`explain`/`privacy`), Prelude v5.11, `7×8` Cross-OS/Device Adapter, `pblang lint` & `doctor --json`. | `stdlib/easy.sapp`, `stdlib/prelude.sapp`, `stdlib/os/universal_device_adapter.sapp`, `stdlib/collections/sovereign_collections.sapp`, `stdlib/core/sovereign_datetime_workflow.sapp` |
| **Visual Beauty, Design System & Adaptive UI** | **10 curated flagship themes** (all exceeding WCAG 2.1 AAA contrast), automatic WCAG contrast guardian, physics easing + damped spring motion engine, zero-overlap responsive layout solver (`watch 240×240` → `4K`), **3-target renderer** (Unicode TUI, self-contained zero-CDN XSS-safe glass HTML5+CSS, native Framebuffer DrawList), `.pbicon` Icon Kit & `tools/pbdesign.sapp`. | `stdlib/ui/sovereign_design_system.sapp`, `stdlib/ui/sovereign_icon_theme_kit.sapp`, `tools/pbdesign.sapp` |
| **Hardware-Near-Peak Speed, Graph/DP & Stage-4 Zero-C** | Zero-copy SIMD-backed `f64buf_*` kernels (`5,118+ MOps/s`, `146×–268×` vs scalar), native BitNet b1.58 `mul=0` (`1,934 MOps/s`, `53×` speedup, `32×` RAM compression), **Graph/A\*/Kruskal MST/Toposort/LCS/Knapsack DP Kit**, SHA-256 `170 MB/s`, backend advisor (`tools/pbperf.sapp`, Grade `S+`), self-hosting AOT compilers & static Stage-4 Zero-C ELF64. | `stdlib/perf/sovereign_hw_peak_engine.sapp`, `stdlib/algorithms/sovereign_graph_algo_kit.sapp`, `tools/pbperf.sapp`, `stdlib/devtools/sovereign_pure_runtime.sapp` |
| **Friendly Non-Intrusive Security, Scoped Lab Overrides & Privacy** | **4 profiles** (`friendly_dev`, `balanced_user`, `strict_vault`, **`authorized_lab`**) + **per-profile Scoped, TTL-bounded, SHA-256 Hash-Chained Override Engine** (`guard_grant_scoped_override`, `guard_revoke_override`, `guard_verify_audit_chain`) enabling authorized Blue/Red-Team & QA harnesses with **0 ambient vulnerability** (non-overridable IMDS/shadow, 0 cross-profile bleed), Zero-Trust kit, `--sandbox`, `TLS 1.3` + `X25519MLKEM768` (`ML-KEM-768`), `PBSH-v1` & `Ed25519`. | `stdlib/security/sovereign_human_guardrails.sapp`, `stdlib/security/sovereign_zero_trust_kit.sapp`, `stdlib/pqc_mlkem768.sapp`, `stdlib/tls.sapp` |
| **Embedded Omni-Polyglot v4** | `156` canonical language families (`519` IDs), **`92` zero-subprocess Pure-`PBLang` native engines** (`+Forth`, `+Prolog`, `+Mustache/Handlebars` XSS-safe, `+SemVer`, `+Markdown Query`, `+Calc/HTTP/URL DSL`, Python, JS/TS, C/Rust/Go/Zig, Lua, Ruby, AWK, R, Julia, Elixir, Perl, Clojure, SQL, JQ, INI/DotEnv, Regex/Glob, Cron, BitNet DSL) + **31 language Transpiler-to-Pure-`PBLang`**. | `stdlib/polyglot.sapp`, `stdlib/polyglot_universal.sapp` |
| **AI, 64-Lang Synthetic DataGen, Sharded BM25/RAG & Formats** | **64-language / 28-script / 12-modality Synthetic Data Generator + Quality Gate** (`100%` completeness/clarity, `0` dupes, `3.0b` domain entropy), **16-Shard Instant Cold-Start + Sub-ms Bilingual Okapi BM25 + RRF Hybrid RAG** (`81–87%` shard skip on cold start), Universal TOML/YAML/INI/Markdown/XML Codecs, Probabilistic Bayes/Softmax/Shannon/JS/Dirichlet/Top-P/ECE/Markov LM & LU/Cholesky/FFT/Kalman/Adam DSP. | `stdlib/search/sovereign_bm25_rag_index.sapp`, `stdlib/data/sovereign_synthetic_data_generator.sapp`, `stdlib/formats/sovereign_formats_codec.sapp`, `stdlib/ai/sovereign_bitnet_tensor.sapp`, `stdlib/ai/sovereign_probabilistic_bayes.sapp`, `stdlib/data/sovereign_dataset_pipeline.sapp` |
| **Networking, IPv4/CIDR, Web/API & Databases** | Native `HTTP/1.1` / `HTTP/2` / `HTTP/3` (`QUIC`, `DoH`/`DoQ`), **Offline IPv4/CIDR Calculator & Splitter, IMDS Classifier, HTTP Smuggling (CL.CL/CL.TE) Guard, 5-Field Cron & JSONL/CLF/Syslog Log Parser**, Fail-Closed URL parser, `:param` HTTP router, A+ security headers, token-bucket rate limiter, sovereign ACID `PBDB`, and PostgreSQL/MSSQL/MySQL drivers. | `stdlib/net/sovereign_net_cidr_dns_kit.sapp`, `stdlib/net/sovereign_web_api_kit.sapp`, `stdlib/net/http2_http3_adaptive.sapp`, `stdlib/db/sovereign_unified_db.sapp` |
| **Mathematics, Science & Quantum (`Q0 → Q3`)** | Complete `MSC2020` symbolic CAS (`90K+` LOC), `CAD` & `CIC` proof kernel, CODATA Physics/SI Units/Chemistry, statevector/Clifford/QEC quantum simulation, `OpenQASM 3.0`, and `Cirq`/`Qiskit` bridges. | `stdlib/mathematics.sapp`, `stdlib/science/sovereign_physics_units_chem.sapp`, `stdlib/quantum_computing.sapp`, `stdlib/quantum/reversible_qmorph_compiler.sapp` |
| **Testing & Developer Tooling** | Zero-boilerplate Sovereign Test Suite (`assert_eq`/`approx`/`throws`/`table_test`/`bench`), `pblang check`, `lint`, `fmt`, `test --coverage`, `fuzz`, `prof`, `debug`, `replay`, `doctor --json`, `lsp` (JSON-RPC 2.0), and built-in emulated release verification. | `stdlib/testing/sovereign_test_suite.sapp`, `stdlib/static_checker.sapp`, `tools/verify_universal_release_emulated.sapp`, `stdlib/devtools/workspace_lsp_v42.sapp` |

---

## Universal Target Matrix

Every `PBLang` release publishes `35` standalone executables and packages verified with `SHA256SUMS.txt` and a `CycloneDX 1.5` SBOM:

| Tier | Supported Platforms & Architectures |
| :--- | :--- |
| **64-bit Desktop & Server** | Linux (`x86_64`, `ARM64`, `RISC-V 64`, `PPC64LE`, `MIPS64EL` + Stage-4 Zero-C Pure ELF), Windows (`x86_64`, `ARM64`), macOS (`Universal2` Fat Mach-O) |
| **Mobile & Web** | Android Universal `.apk` (`arm64-v8a` + `x86_64`, APK Sig v2) & CLI, Apple iOS (`arm64` Mach-O), WebAssembly / WASI (`wasm32`), HTML5 PWA (`--target web`) |
| **32-bit Systems & MCUs** | Linux (`i386`, `ARMv7hf`, `armel`, `MIPS32`, `PPC32`), Windows (`i686`), Bare-Metal MCUs (`Cortex-M0/M4`, `RV32IM`) |
| **16-bit & 8-bit Legacy / Retro** | `16-bit` 8086 DOS (`.COM`), `8-bit` Z80 CP/M (`.COM`), MOS 6502 C64 (`.PRG`), Atmel AVR ATmega328P (`.HEX`) |
| **Freestanding Bare-Metal** | Ring-0 `x86_64` / `x86` kernels & UEFI `PE32+` bootloaders (`--target baremetal-x64`, `baremetal-x86`) |

---

## Documentation & Resources

- **[`CHEATSHEET.md`](CHEATSHEET.md)** — Complete 1-page syntax, stdlib & pitfall guide for humans and LLMs
- **[`docs/README.md`](docs/README.md)** — Full language specification, compiler architecture, and module guides
- **[`examples/`](examples)** — Runnable `.sapp` examples across CLI, GUI, math, networking, AI, and quantum
- **[`tests/README.md`](tests/README.md)** — Test suites, coverage, and fuzzing
- **[`SECURITY.md`](SECURITY.md)** — Security model, sandboxing, and supported versions
- **[`CHANGELOG.md`](CHANGELOG.md)** — Full version-by-version release history

---

## License & Attribution

Licensed under **Apache-2.0** (see [`LICENSE`](LICENSE) and [`NOTICE`](NOTICE)).  
Created by **Panagiotis (Panos) Biazis ([@PanosBiazis](https://github.com/PanosBiazis))**.
