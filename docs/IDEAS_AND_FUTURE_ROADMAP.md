# Ideas & Future Roadmap — PBLang

> **Honest Scope Separation:** Everything documented in [`README.md`](../README.md) reflects currently implemented and tested `PBLang v6.6.0` capabilities. Everything below represents **future ideas, long-term engineering goals, and unimplemented or partially prototyped research items** preserved transparently so no ideas are lost and no unverified claims are mixed into core documentation.

## 1. Compiler & Self-Hosting Roadmap

- **Full Stage-4 Pure-PBLang Host Parity**: Expand the Stage-4 zero-C pure-PBLang compiler and runtime (`stdlib/devtools/sovereign_pure_runtime.sapp` and native code generators) until it achieves 100% feature parity with the Stage-3 C99 portable bootstrap VM (`runtime_stage3/`) across Linux, Windows, macOS, BSD, WASI, and embedded targets.
- **Native Multi-Threaded AOT Codegen**: Extend Stage-4 native emitters with full native OS threading, lock-free arenas, and profile-guided optimization (PGO) across `x86-64`, `ARM64`, and `RISC-V 64`.
- **Closing Remaining Benchmark Gaps**: Close the remaining workload gaps documented transparently in [`docs/BENCHMARKS.md`](BENCHMARKS.md) where C/Rust/C++ ahead-of-time compilers currently outperform PBLang.

## 2. Formal Verification & Proof Ecosystem

- **PBMathlib Expansion Beyond 507 Theorems**: Grow `stdlib/math/sovereign_lean_auto_tactics.sapp` and `stdlib/math/lean_cic_prover.sapp` toward broader real analysis, measure theory, cryptography soundness proofs, and automated verification of additional stdlib modules.
- **End-to-End Verified Native Emitters**: Extend `sovereign_isa_verifier.sapp` beyond `x86-64` and `ARM64` ELF64 to verify PE32+, Mach-O, RISC-V ELF, and WASM32 outputs against formal semantics.

## 3. Hardware, Embedded & Quantum Frontiers

- **Direct Physical QPU Cloud/Hardware Pilots**: Move beyond local statevector/Clifford/QEC simulation and `OpenQASM 3.0`/`Cirq`/`Qiskit` export bridges to verified end-to-end execution adapters for physical quantum hardware providers.
- **Physical HIL CI Matrix**: Complement QEMU/emulated universal release checks (`tools/verify_universal_release_emulated.sapp`) with automated hardware-in-the-loop verification across physical ARM64, RISC-V, macOS Apple Silicon, Windows, Android, iOS, and microcontroller boards.
- **Hardware Synthesis & Custom Silicon Exploration**: Research direct HDL/FPGA synthesis flows and hardware acceleration targets beyond software simulation.

## 4. Ecosystem, Tooling & Governance

- **GitHub Linguist `.sapp` Grammar Upstreaming**: Submit an official TextMate grammar and Linguist entry so GitHub natively recognizes `.sapp` repositories as `PBLang` instead of unclassified/secondary languages.
- **Federated Signed Package Registry**: Design an optional decentralized package mirror with mandatory `Ed25519` signature verification, reproducible lockfiles, and `CycloneDX 1.5` SBOM attestation.
- **IDE & Language Server Depth**: Expand `workspace_lsp_v42.sapp` with semantic refactorings, contract-proof hover diagnostics, and cross-file call-hierarchy navigation.
