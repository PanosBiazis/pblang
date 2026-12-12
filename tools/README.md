# PBLang Self-Hosted Compiler & Pure-PBLang CLI Toolchain (`tools/`)

This directory contains **`57` 100% Pure-PBLang (`.sapp`)** compiler drivers, developer workflows, diagnostic/lint/benchmark/design/performance tools, security & OPSEC privacy auditors, universal cross-device release bundlers, and emulated release verifiers for **PBLang `5.21.0`** — with **zero Python or Node.js scripts**.

All `57/57` pure-PBLang tools support clean `NO_COLOR` / `COLUMNS`-responsive TUI output and pass strict static/security verification.

---

## Flagship Pure-PBLang CLI Tools (`5.21.0`)

| File | Description |
| :--- | :--- |
| [pbc.sapp](pbc.sapp) | Self-hosted PBLang compiler driver supporting `.pbck` v1 bytecode (`--target pbck`), hosted `C99` (`--target c`), Stage-4 SSA/SIMD self-hosting static Linux `x86-64 ELF64` (`--target x64`), dynamic OS-FFI `ELF64` (`--target x64-dyn`), Windows `PE32+` `.exe` (`--target pe64`), `ARM64 ELF64` (`--target arm64`), `RISC-V 64` (`rv64`), `WASM32` (`--target wasm`), and `<= 32-bit` targets (`--target x86`, `pe32`, `rv32`, `dos16`, `cpm80`, `c64`, `avr8`). |
| [pbdoctor.sapp](pbdoctor.sapp) | Pure-PBLang runtime, hardware, CPU/SIMD, multi-core `PBLANG_WORKERS`, OS/BSD, and toolchain diagnostics (`pblang doctor --json`). |
| [pblint.sapp](pblint.sapp) | Strict Pure-PBLang static linter with Levenshtein identifier hints, unused/pitfall checks, and security hygiene rules (`pblang lint <file.sapp>`). |
| [pbflow.sapp](pbflow.sapp) | Human-first developer flow CLI (`guide`, `new <cli\|web\|ai\|data\|script\|test\|lab_audit> <name>`, `override-demo`, `explain <file.sapp>`, `privacy <file.sapp>`, `doctor`). |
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
# Run hardware/runtime diagnostics, flow guide, and docs/privacy audit
pblang doctor --json
pblang run tools/pbflow.sapp -- guide
pblang run tools/ci_docs_privacy_audit.sapp --allow-all
```
