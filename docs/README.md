# PBLang Documentation Hub (`6.5.0`)

Welcome to the official documentation hub for **PBLang `6.5.0` (`PB-NooGraph Total Sweep — All OS & All Devices`)**. Every guide below is organized by topic so you can quickly find language semantics, decoupled reuse & zero-import leaf micro-kernels, `PB-NooGraph v6.5.0` 8-silicon optimization, Total-Sweep pass planning & aggregate supremacy certification, work-stealing parallel/SIMD planning, 5-axis zero-loss dominance verification, binary-size budgets, full multi-resource telemetry & 10-backend routing, the hardened Sovereign Zero-Rust multi-core VM/JIT & compact Stage-4 Zero-C / Cross-OS 2nd-Wave self-hosting compilers (`64/32/16/8-bit` + Windows PE64 + Linux/macOS ARM64 + BSD/Mobile/WASI), security & supply-chain guarantees, real-time OS shield AV, DataFrames & SQL-Lite, landmark formal theorem proving (`PBMathlib 507/507`, `0 sorry`), AI/BitNet/PBW, quantum computing, and full transparent performance & resource benchmarks.

---

## 1. Language, Benchmarks, Decoupled Reuse, Zero-Rust Host VM & Native Compilers

| Guide | Description |
| :--- | :--- |
| [Open Benchmarks (All 108 Workloads × 17 Languages × Full Resource Telemetry)](BENCHMARKS.md) | Full zero-cherry-picking, zero-omission benchmark dossier across all 108 workloads (`[1]..[108]`) comparing all 10 `PBLang` backends against 17 programming languages with full `min/med/avg/max` CPU, RAM, Page Faults, Context Switches, Binary Size, Energy/Thermal, Storage, GPU/TPU, UI/Browser, 8-silicon/8-OS efficiency, `PBMathlib 507/507`, and every remaining gap. |
| [Language Semantics](Language_Semantics.md) | Core syntax, lexical scoping, closures, error handling (`try`/`catch`), `defer`, modules, contracts, and type rules. |
| [Decoupled Reuse & Dependency Guide](DECOUPLED_REUSE_AND_DEPENDENCY_GUIDE.md) | 3-Tier Reuse Hierarchy (VM Builtins $\rightarrow$ 0-Import Leaf Micro-Kernels `pb_noograph_*`/`sovereign_lean_auto_tactics`/`binary_codec`/`text_primitives`/`cli_common`/`civil_date` $\rightarrow$ Domain Engines), deduplication map, honest Stage-3 vs Stage-4 dependency truth table, and `tools/pbreuse_audit.sapp`. |
| [Execution Pipeline](Execution_pipeline.md) | End-to-end pipeline: Tokenizer $\rightarrow$ Parser $\rightarrow$ AST $\rightarrow$ Optimizing Bytecode / IR $\rightarrow$ Hardened Sovereign Zero-Rust Host VM/JIT (`runtime_stage3/`, multi-core `PBLANG_WORKERS`, `f64buf` `hpc_gemm`) or Pure-PBLang Native Compilers (`stdlib/native/`, Stage-4 Zero-C `stdlib/devtools/sovereign_pure_runtime.sapp`). |
| [Executable Targets](Executable_targets.md) | Supported output targets (`36` universal release artifacts): Zero-Rust `PBLZREXE` bundles, Pure-PBLang Stage-4 static Linux `ELF64` (`--target x64`, `ELF_MIN 199 B/364 B/367 B`, `0 RWE`), Dynamic `ELF64` (`--target x64-dyn`), BSD adapter, Windows `PE32+` `.exe` (`--target pe64`, in-place `[rbp+disp8]`, branchless `CMOV`, inverted loops, `NX_COMPAT=1`, `0 RWX`), macOS `Universal2` & Apple Silicon Mach-O / Linux `ARM64` (`CSEL`/`CBZ`/`CBNZ`, inverted loops, `MADD`/`FMADD`/`LSL`, `0 RWX`), `RISC-V`, `WASM32` (`--target wasm`, `select`, `i64.rotl`, LICM, bottom-tested loops, `5.27×` vs V8 JS), Android `.apk`, iOS, `C99`, `.pbck`, `32-bit` (`elf32_x86`/`pe32_x86`/`elf32_rv32`), `16-bit` DOS, and `8-bit` Z80/6502/AVR8 (inverted loops & peepholes, `0 RWX`). |
| [Memory Model & Lifetimes](memory.md) | Safe-point adaptive mark-and-sweep GC (`runtime_stage3/`), 64 KiB OS-page slab/`@region` GC, Cheney 2-space copying GC + `MADV_DONTNEED` (`codegen_x64.sapp`), Micro-VM bounds hardening, and deterministic `defer` cleanup. |
| [Threads & Concurrency](Threads.md) | Structured concurrency, `PBLANG_WORKERS` multi-core execution, deterministic parallel map-reduce (`stdlib/runtime/sovereign_parallel_stream_engine.sapp`), green fibers, bounded ring buffers, and Multi-Core Resource Governor (`stdlib/core/sovereign_multicore_resource_governor.sapp`). |
| [Serialization](Serialization.md) | Deterministic JSON + recursive JSON Schema validator (`stdlib/devtools/sovereign_profiler_docgen_suite.sapp`), `.pbck` v1 bytecode, TOML/YAML/INI/Markdown/XML codecs (`stdlib/formats/sovereign_formats_codec.sapp`), 0-import `binary_codec.sapp`, DateTime/TZ/Base32/Base64URL/Base58/Glob codecs (`stdlib/core/sovereign_datetime_tz_codec_kit.sapp`), and `PBW1`/`PBW2`/`PBZ2` compressed tensor archives. |
| [PBLang Everywhere](PBLang_Everywhere.md) | Cross-platform deployment across Linux, BSD, Windows, macOS, WebAssembly, Android, iOS, bare-metal Ring-0, and microcontrollers (`stdlib/os/universal_device_adapter.sapp`). |

---

## 2. Security, Memory Safety & Supply-Chain Defense

| Guide | Description |
| :--- | :--- |
| [Safety & Memory Guarantees](Safety.md) | Spatial (`W^X`, Micro-VM/JIT bounds checking), Temporal (`0` UAF/Double-Free, deterministic `defer`), Initialization, `comptime` budget caps, and Arithmetic safety (`stdlib/safety_guard.sapp`). |
| [Security Analysis](Security_Analysis.md) | Default-on static taint analysis, Real-Time OS Shield AV (`stdlib/security/sovereign_realtime_shield_av.sapp`), 4 guardrail profiles + scoped TTL/SHA-256 audited lab overrides (`stdlib/security/sovereign_human_guardrails.sapp`), and SQLi/XXE/HTTP-CRLF/smuggling guards. |
| [Capability Model](Capability_model.md) | Hardened multi-bit capability sandbox (`--sandbox`, locked CLI denials across `fs`, `net`, `http`, `exec`, `ffi`, `env`) with canonicalized `stdlib:...` imports and Linux Landlock/Seccomp-BPF isolation. |
| [Lockfile & Supply-Chain Contract](Lockfile_contract.md) | Portable relative content-addressed `pblang.lock` (`pblang-package-tree-v2`), `Ed25519` manifest binding, zero-install-hook hermetic manifests, Trojan Source (`CVE-2021-42574`) blocker, Apache-2.0 release bundling, `CycloneDX 1.5` SBOM, and `tools/ci_docs_privacy_audit.sapp`. |
| [Bootstrap Safety](Bootstrap_safety.md) | 3-stage & Stage-4 Zero-C native self-hosting fixed-point verification and TOCTOU source-replacement protection. |
| [Crash Resistance](Crash_resistance.md) | Fail-closed VM and runtime recovery invariants without host panics. |
| [Controlled Execution](Controlled_execution.md) | Resource quotas, instruction/tick/`comptime` budgets, memory ceilings, and `execve` child process supervision (`stdlib/linux_process.sapp`). |
| [TLS & Post-Quantum Security](TLS_notes.md) | Zero-OpenSSL `TLS 1.3` + `QUIC`, HTTP CRLF/redirect/smuggling guards, PEM inspection (`stdlib/tls.sapp`), NIST FIPS 203 `ML-KEM-768` (`stdlib/pqc_mlkem768.sapp`), `Ed25519`, and RFC-4231/5869/6962 HMAC/HKDF/Merkle. |
| [Fuzzing](Fuzzing.md) | Compiler, parser, and bytecode VM coverage-guided shrinking fuzzing harnesses. |

---

## 3. Standard Library, Data, Studio UI & Tooling

| Guide | Description |
| :--- | :--- |
| [Data Storage](Data_Storage.md) | Columnar DataFrame + Fail-Closed Read-Only SQL-Lite engine (`stdlib/data/sovereign_dataframe_sql_engine.sapp`), Sovereign ACID `PBDB` (`stdlib/db/sovereign_unified_db.sapp`), native SQLite/PostgreSQL/MSSQL/MySQL drivers, and 16-shard BM25/HNSW-Lite search. |
| [CDN & Edge Caching](CDN_Caching.md) | Provider-neutral regional/edge caching and deterministic cache invalidation. |
| [Visual Designer, Sovereign Studio & Modern UI](Visual_Designer.md) | Sovereign Visual Design System (`stdlib/ui/sovereign_design_system.sapp`, 10 WCAG AAA themes, TUI/HTML5/Framebuffer DrawList, `NO_COLOR`/`COLUMNS`-aware CLI polish, `tools/pbdesign.sapp`), Sovereign Studio (`pblang studio`), and declarative desktop/web/mobile UI (`stdlib/modern_ui.sapp`). |
| [Tooling & CLI](Tooling.md) | `pblang run`, `check`, `lint`, `test`, `doctor`, `fmt`, `build`, `lsp`, and `58+` 100% Pure-PBLang CLI tools (`tools/pbc.sapp`, `pbdoctor.sapp`, `pblint.sapp`, `pbreuse_audit.sapp`, `pbflow.sapp`, `pbdesign.sapp`, `pbperf.sapp`, `pbbench.sapp`, `verify_universal_release_emulated.sapp`). |
| [Language Server Protocol (LSP)](lsp.md) | Multi-file Workspace LSP (`stdlib/devtools/workspace_lsp_v42.sapp`) and VS Code extension (`editors/vscode/` `v5.22.0`) with diagnostics, completions, hover, inlay hints, snippets, and go-to-definition. |
| [FFI Contract](FFI_contract.md) | Capability-guarded Foreign Function Interface (`dlopen` / `LoadLibraryA` & `x64-dyn`) and LIFO unwind safety. |
| [Embedding PBLang](Embedding.md) | Embedding the Zero-Rust C99 VM or optional legacy Rust workspace (`Embedding_lifecycle.md`). |
| [Protocols](Protocols.md) | `HTTP/1.1`, `HTTP/2`, `HTTP/3` (`QUIC`), `DoH`/`DoQ`, WebSocket, IPv4/CIDR (`stdlib/net/sovereign_net_cidr_dns_kit.sapp`), and binary wire protocols. |

---

## 4. Hardware Governor, Embedded, Quantum & Scientific Computing

| Guide | Description |
| :--- | :--- |
| [Embedded Programming](Embedded_Programming.md) | Microcontroller descriptors (`Arduino Uno R4 WiFi`, `ESP32-D`, `ATmega328P AVR8`), deterministic emulators, and hardware bus discovery (`Embedded_GPIO.md`). |
| [OS & Freestanding Development](OS_Development.md) | Direct Linux syscall native binaries (`codegen_x64.sapp`), Stage-4 Zero-C ELF64 (`stdlib/devtools/sovereign_pure_runtime.sapp`), Zero-Rust host runtime (`runtime_stage3/`), and freestanding Ring-0/UEFI primitives. |
| [GPU & Hardware Governor Stack](GPU_Stack.md) | Multi-Core Resource Governor (`stdlib/core/sovereign_multicore_resource_governor.sapp`), Multi-Accelerator Hardware Governor (`stdlib/hardware_governor.sapp`), Multi-Sensor HW RAPL/Battery Power Probe (`stdlib/security/sovereign_realtime_shield_av.sapp`), and `f64buf_*` / `hpc_gemm` SIMD & `@gpu` SPIR-V dispatch. |
| [Standalone AI Ecosystem (`pbAI` & `noophyon`)](https://github.com/PanosBiazis/pbai) | Standalone [`pbai`](https://github.com/PanosBiazis/pbai) and [`noophyon`](https://github.com/PanosBiazis/noophyon) repositories, plus Pure-PBLang `PBW2` BitNet `mul=0` loader (`stdlib/ai/sovereign_bitnet_checkpoint_loader.sapp`), `PBW1`/`PBW2` compression (`stdlib/ai/sovereign_noophyon_pbw_v8.sapp`, `stdlib/ai/sovereign_pbw_v2_nary_compress.sapp`), 64-lang synthetic data generator (`stdlib/data/sovereign_synthetic_data_generator.sapp`), and ONNX CPU inference. |
| [Quantum & Scientific Providers](Quantum_providers.md) | Complete `MSC2020` symbolic CAS (`stdlib/mathematics.sapp`), CODATA Physics/SI/Chemistry (`stdlib/science/sovereign_physics_units_chem.sapp`), statevector/Clifford/QEC quantum simulation (`OpenQASM 3.0`, `Cirq`/`Qiskit` bridges, `stdlib/quantum_computing.sapp`), and DNA bioinformatics (`stdlib/bioinformatics_dna.sapp`). |

---

## 5. Benchmarks, Reports & Historical Archive

- [Benchmarking Guide](Benchmarking.md) & [Performance Contracts](Performance_Contracts.md)
- [Validation & Benchmark Reports (`docs/reports/`)](reports) — Detailed verification reports, benchmark session logs, and JSON evidence.
- [Historical Architecture Notes (`docs/archive/`)](archive) — Archived design plans, roadmaps, and migration records.
