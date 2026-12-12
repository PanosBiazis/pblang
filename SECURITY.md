# Security & Privacy Policy (`PBLang 5.27.0`)

## Supported Versions

| Version | Channel | Supported | Security Updates |
| :--- | :--- | :--- | :--- |
| **`5.27.x`** | **`stable`** | ✅ **Yes** | Active support — **100% Pure-`PBLang` (`0` C LOC changed) Stage-4 256-bit AVX2+FMA 0-Libc Vector Intrinsics (`s4_f64_dot`, `s4_f64_sum`, `s4_f64_axpy`, `s4_f64_gemm`), 8–9 GPR Register Allocator, Branchless Conditional Increments, Tail Call Optimization (TCO), Leaf XMM-Pinning (`xmm8..xmm15`) & Safe Overflow Mode (`set_overflow_check(true)`, `5.27.0-stage4-pure`) + 0-Import `PBMathlib 132+` Lean-4.36-Class Automated Theorem Prover (`sovereign_lean_auto_tactics.sapp`, `tools/pbprove.sapp`: `tac_calc`, `tac_by_cases`, `tac_induction_poly`, `grind`/`#grind_lint`, `ring`, `field_simp`, `omega`, `linarith`, `nlinarith`, `simp`/`simp?`, `norm_num`, `tauto`, `decide`, `verify_termination`, `verify_algebraic_laws`, `132+` verified theorems, `0 sorry`)**, plus Stage-3 Performance Engine Overhaul (x64 JIT `OP_MOD` & `OP_DIV`/`OP_MOD` OSR, shadow-invalidated Builtin IC, lazy `PbStr` hashing, zero-alloc JSON & streaming `SHA-NI` SHA-256, AVX2+FMA `bitnet_matvec` & `f64buf_*`, lazy OpenCL `hpc_gemm`), Universal Smart & Isolated Test Runner (`sovereign_isolated_test_runner.sapp`, `tools/pbtest_isolated.sapp`, `pbflow test`), 3-Tier Sovereign Engine Contracts & Dual-Mode Differential Verifier, Non-Blocking SSOT Advisor, Decoupled 0-Import Leaf Micro-Kernels & Reuse Auditor, Hardened Multi-Bit Capability Mask & CLI Sandbox Lock, Ed25519 Manifest Binding, HTTP CRLF/Redirect Guard, `comptime` Budget Enforcement, Fail-Closed Read-Only SQL-Lite Engine, Real-Time OS Shield AV, SHA-256 `PBW2-BITNET-CKPT` Loader, RFC HMAC/HKDF/Merkle, Scoped Audited Lab Overrides & Hybrid PQC TLS 1.3 |
| `5.15.x – 5.26.x` | `maintenance` | ✅ Yes | Previous `5.15–5.26` (`5.23`/`5.24`/`5.25`/`5.26`) series; upgrade to `5.27.0` recommended |
| `5.14.x` | `maintenance` | ✅ Yes | Previous `5.14` Scoped Audited Lab Overrides & 64-Lang Synthetic DataGen series; upgrade to `5.27.0` recommended |
| `5.13.x` | `maintenance` | ✅ Yes | Previous `5.13` Human-First Easy/Flow, Visual Design System & HW-Peak Speed series; upgrade to `5.27.0` recommended |
| `5.12.x` | `maintenance` | ✅ Yes | Previous `5.12` BM25/RAG, Formats Codec & Omni-Polyglot v4 series; upgrade to `5.27.0` recommended |
| `5.11.x` | `maintenance` | ✅ Yes | Previous `5.11` Omni-Polyglot v3 & 7 Stdlib Pillars series; upgrade to `5.27.0` recommended |
| `5.10.x` | `maintenance` | ✅ Yes | Previous `5.10` Omni-Polyglot v2, UI Kit & Linear Algebra/DSP series; upgrade to `5.27.0` recommended |
| `5.9.x` | `maintenance` | ✅ Yes | Previous `5.9` Omni-Polyglot & Pure CLI Tools series; upgrade to `5.27.0` recommended |
| `5.8.x` | `maintenance` | ✅ Yes | Previous `5.8` Ergonomics, BitNet & Prelude series; upgrade to `5.27.0` recommended |
| `5.7.x` | `maintenance` | ✅ Yes | Previous `5.7` Quantum Perception & Synthetic Data series; upgrade to `5.27.0` recommended |
| `5.6.x` | `maintenance` | ✅ Yes | Previous `5.6` High-Performance Perception & Weights series; upgrade to `5.27.0` recommended |
| `5.5.x` | `maintenance` | ✅ Yes | Previous `5.5` Multimodal Perception & Weights series; upgrade to `5.27.0` recommended |
| `5.4.x` | `maintenance` | ✅ Yes | Previous `5.4` Universal RAM Governor & Stage-4 Pure Runtime series; upgrade to `5.27.0` recommended |
| `5.3.x` | `maintenance` | ✅ Yes | Previous `5.3` Quantum-Native `Q-MORPH` & Physics-Bound Crypto release; upgrade to `5.27.0` recommended |
| `5.2.x` | `maintenance` | ✅ Yes | Previous `5.2` Post-Transformer release; upgrade to `5.27.0` recommended |
| `5.1.x` | `maintenance` | ✅ Yes | Previous `5.1` pure-microkernel release; upgrade to `5.27.0` recommended |
| `5.0.x` | `maintenance` | ✅ Yes | Sovereign `5.0` series; upgrade to `5.27.0` recommended |
| `4.0.x – 4.2.x` | `maintenance` | ⚠️ Security fixes only | `4.x` Dual-Lock / Closed-Shield series; upgrade to `5.27.0` recommended |
| `2.0.x – 3.0.x` | `legacy` | ❌ No | Superseded by `5.27.0` |
| `< 2.0.0` | `legacy` | ❌ No | Unsupported historical series |

---

## Built-In Security Architecture (`PBLang 5.27.0`)

PBLang `5.27.0` is engineered around **100% Pure-PBLang Sovereign Auditable Subsystems**, **Formal Verification & Automated Proof Soundness** (`stdlib/math/sovereign_lean_auto_tactics.sapp` + `tools/pbprove.sapp`: fail-closed `tac_calc` equational/inequality chains, `tac_by_cases` arithmetic/propositional case splits, `tac_induction_poly` mathematical induction, Farkas-certified `linarith`, SOS `nlinarith`, GCD/integer `omega`, congruence-closure `grind` with `#grind_lint` non-termination detector, lexicographic `verify_termination`, `132+` verified theorems, `0 sorry`), **Safe High-Performance VM/JIT & Native Codegen** (Stage-4 256-bit AVX2+FMA 0-libc vector intrinsics `s4_f64_dot/sum/axpy/gemm` with exact unaligned scalar tails, 8–9 GPR register allocator, branchless conditional increments, constant-stack TCO, Leaf XMM-pinning `xmm8..xmm15`, NaN-safe `f64_gt/ge/min/max`, explicit overflow-trap safety via `set_overflow_check(true)`, 0-libc native heap buffers `s4_bytes_*`/`s4_i64_*`/`s4_f64_*`, shadow-invalidated builtin inline caches, exact `OP_MOD`/`OP_DIV` zero-divisor and `> 2^53` bailout traps, caller-saved XMM spill safety, zero-alloc streaming `SHA-NI` SHA-256), **Universal Least-Privilege Isolated Test Execution (`stdlib/testing/sovereign_isolated_test_runner.sapp`, `tools/pbtest_isolated.sapp`)**, **3-Tier Sovereign Engine Contracts with Blast-Radius Fault Containment & Fail-Closed Differential Verification (`stdlib/core/sovereign_engine_contracts.sapp`)**, **Decoupled Acyclic Module Reuse (`tools/pbreuse_audit.sapp`, `stdlib/devtools/sovereign_ssot_advisor.sapp`)**, **Hardened Multi-Bit Capability Isolation & CLI Sandbox Lock**, **Ed25519 Manifest Binding**, **Fail-Closed HTTP CRLF/Redirect/Smuggling & SQLi Guards**, **Bounded Micro-VM & `comptime` Budgets**, **Real-Time OS Shield AV**, **Non-Blocking Scoped TTL/Audited Security Guardrails**, **Constant-Time & Post-Quantum Cryptography**, and **By-Default Supply-Chain & Public Privacy Hardening**:

1. **Hardened Multi-Bit Capability Isolation, Least-Privilege Isolated Test Runner, CLI Sandbox Lock & OS Kernel Sandbox (`--sandbox`, `runtime_stage3/`, `stdlib/testing/sovereign_isolated_test_runner.sapp`, `stdlib/vm/sovereign_pure_microkernel.sapp`, `stdlib/concurrency/green_fibers_doh_sandbox.sapp`)**:
   - `pblang run script.sapp --sandbox` enforces strict multi-bit capability bitmasks and locks CLI sandbox denials so ambient file system (`--deny-fs`), network (`--deny-net`), HTTP (`--deny-http`), SQLite, subprocess (`--deny-exec`), environment, and native FFI (`--deny-ffi`) capabilities cannot be escalated, while permitting canonicalized, symlink-free `stdlib:...` imports.
   - `tools/pbtest_isolated.sapp` and `pbflow test` automatically classify each test by static capability analysis (`sandbox_pure`, `sandbox_stdlib`, `sandbox_fs`, `sandbox_fs_exec`, `allow_all`, or explicit `// @test-caps:` override), strip `DISPLAY`/`XAUTHORITY`/`WAYLAND_DISPLAY` for zero GUI leakage, provision auto-cleaned per-test `TMPDIR` directories, enforce per-test timeouts & `--strict-sandbox` mode, and run post-run workspace hygiene checks.
   - Unprivileged kernel sandboxing compiles and probes Linux `Landlock` (`LANDLOCK_CREATE_RULESET_VERSION`), `Seccomp-BPF` syscall filters, `PR_SET_NO_NEW_PRIVS`, and Windows `JobObject` process isolation.
   - Micro-VM operand/frame bounds, JIT `OP_NOT_EQ`/`OP_MOD`/`OP_DIV` OSR safety (div-by-zero traps & `> 2^53` bailout), shadow-invalidated builtin IC, and deterministic `comptime` execution budgets protect against memory-safety, stale-cache, and resource-exhaustion faults.
2. **Real-Time OS Shield AV, Fail-Closed HTTP/SQL Guards & Scoped Lab Overrides (`stdlib/security/sovereign_realtime_shield_av.sapp`, `stdlib/security/sovereign_human_guardrails.sapp`, `stdlib/data/sovereign_dataframe_sql_engine.sapp`)**:
   - 5-layer disk scanner + live `/proc` process & TCP behavioral auditor + SHA-256 verified Quarantine Vault + anti-tamper hardware RAPL/battery power probe.
   - Fail-closed HTTP CRLF/header-injection, redirect, and `CL.CL`/`CL.TE` smuggling guards, plus Read-Only SQL-Lite query validation rejecting SQLi/DDL/multi-statement payloads across stdlib and CLI tools (`57/57` clean).
   - 4 guardrail profiles (`friendly_dev`, `balanced_user`, `strict_vault`, `authorized_lab`) with scoped, TTL-bounded, SHA-256 hash-chained overrides keeping IMDS (`169.254.169.254`) and `/etc/shadow` strictly non-overridable.
3. **Cryptographic Anti-HashDoS, Linear-Time Anti-ReDoS & Bomb-Proof Archives**:
   - Dynamic maps in `stdlib/vm/sovereign_pure_microkernel.sapp` use per-process `128-bit` CSPRNG-seeded **`SipHash-1-3` / `SipHash-2-4`**, neutralizing collision-flooding HashDoS attacks.
   - `stdlib/text/pikevm_linear_regex.sapp` guarantees strict `O(M * N)` Thompson NFA / `PikeVM` matching with zero catastrophic backtracking.
   - `stdlib/compression/deflate_gzip_zstd_lz4_archive.sapp` enforces strict decompression-bomb byte ceilings and blocks `Zip-Slip` (`../` and symlink escapes) before extraction.
4. **Compile-Time `@constant_time` / `@zeroize` Verifier & Zero-OpenSSL Hybrid Post-Quantum TLS 1.3 (`stdlib/security/ct_zeroize_stdlib_index.sapp`, `stdlib/net/zero_openssl_tls13_pqc_quic.sapp`)**:
   - Static AST/IR verification rejects secret-dependent branches, table lookups, and variable-time divisions inside `@constant_time` functions and verifies `@zeroize` buffer wiping on every exit path.
   - Pure-PBLang `TLS 1.3` (`RFC 8446`) and `QUIC` (`RFC 9000/9001`) implement hybrid post-quantum key exchange (`X25519MLKEM768`: NIST `FIPS 203` `ML-KEM-768` + `X25519`), `FIPS 204` `ML-DSA`, `ChaCha20-Poly1305`, `Ed25519`, `FIDO2 / WebAuthn CTAP2`, Hardware `TPM 2.0`, and `PKCS#11 v3.2` non-extractable HSM session policies (`CKA_EXTRACTABLE = false`).
5. **Unicode `UTS #39` Anti-Spoofing, Safe Editor Tooling & Taint-Safe Surfaces (`stdlib/text/unicode16_greek_sovereign.sapp`, `tools/pbsecure.sapp`, `editors/vscode/`)**:
   - Detects `CVE-2021-42574` Trojan Source Bidi overrides and `UTS #39` Cyrillic/Greek/Latin mixed-script homoglyph spoofing, enforces parameterized SQL/PBDB queries, sets `A+` HTTP security headers, and escapes shell metacharacters in VS Code terminal command invocations.
6. **Ed25519 Manifest Binding, Signed Lockfiles, `CycloneDX 1.5` SBOM & Pure-PBLang Public Privacy Gate (`stdlib/devtools/pkg_init_bench_sbom.sapp`, `tools/ci_docs_privacy_audit.sapp`)**:
   - Every release binds manifests with `Ed25519`, bundles Apache-2.0 `LICENSE`/`NOTICE`, and produces verifiable `SHA256SUMS.txt` and `CycloneDX 1.5` SBOM manifests, while `tools/ci_docs_privacy_audit.sapp` blocks local workstation paths, RFC1918 LAN IPs, private keys, and credentials across all tracked sources and release archives.

---

## Reporting a Vulnerability

Please report suspected vulnerabilities privately via [GitHub Security Advisories](https://github.com/PanosBiazis/pblang/security/advisories/new) rather than opening a public issue. Include a minimal `.sapp` reproduction script and the output of `pblang --version`.
