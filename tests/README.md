# PBLang Verification & Safety Test Suite (`tests/`)

This directory contains the automated verification tests for **PBLang `5.29.0`**, spanning the complete `v5.0.0 → v5.29.0` evolution: **100% Pure-`PBLang` (`0` C LOC changed) Stage-4 Universal Granlund-Montgomery Magic-Multiplier Signed `/` & `%`, Hardware 32-bit `rol`/`ror` & Mask Elision, SIB `disp8` Folding, Branchless `min3`/`max3` `CMOV` Chains, 256-bit AVX2+FMA / SSE4.2 CRC32C / Stencil5 / FFT & Zero-Libc Linux `clone`+`futex` Multi-Core Intrinsics (`s4_bytes_fill`, `s4_bytes_fill_linear`, `s4_bytes_fill_lut4`, `s4_bytes_crc32_ieee`, `s4_bytes_crc32c`, `s4_f64_stencil5`, `s4_f64_fft_stage`, `s4_nproc`, `s4_parallel_gemm`, `s4_parallel_for`) & `PBMathlib 217+` Lean-4.36-Class Automated Theorem Prover (`tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `221` verified theorems, `0 sorry`)** (`tests/v5290_stage4_magicdiv_rotl_avx2_multicore_and_pbmathlib217_test.sapp`), Stage-4 Automatic Leaf Function Inlining, Branchless `CMOV` Lowering, Loop-Invariant 64-bit Constant Hoisting, Frame-Pointer-Free Recursive Prologues, 256-bit AVX2+FMA & Bit-Op 0-Libc Intrinsics (`s4_f64_transpose`, `s4_f64_matvec`, `s4_bytes_count`, `s4_bytes_xor`, `s4_i64_popcnt`, `s4_i64_ctz`, `s4_i64_clz`) & `PBMathlib 167+` (`tests/v5280_stage4_inline_cmov_avx2_transpose_and_pbmathlib167_test.sapp`), Stage-4 256-bit AVX2+FMA 0-Libc Vector Intrinsics (`s4_f64_dot`, `s4_f64_sum`, `s4_f64_axpy`, `s4_f64_gemm`), 8–9 GPR Register Allocator, Branchless Predication, Tail Call Optimization (TCO) & `PBMathlib 132+` (`tests/v5270_stage4_avx2_9gpr_tco_and_pbmathlib130_test.sapp`), Stage-4 Leaf XMM-Pinning (`xmm8..xmm15`), `f64_gt/ge/min/max`, 0-Libc Native Heap Buffers (`s4_bytes_*`, `s4_i64_*`, `s4_f64_*`) & Lean-4.36-Class Automated Theorem Prover (`tests/v5260_stage4_xmm_pin_and_lean4_auto_prover_test.sapp`), Extreme Performance Stage-4 Direct XMM `f64` Lowering & Exact Signed Power-of-2 Strength Reduction + Stage-3 JIT/SIMD/SHA-NI Engine Overhaul (`tests/v5250_extreme_perf_stage4_xmm_jit_simd_test.sapp`), Universal Smart & Isolated Test Runner (`stdlib/testing/sovereign_isolated_test_runner.sapp`, `tools/pbtest_isolated.sapp`, `pbflow test`), Stage-4 Native IEEE-754 `f64`/SSE2 x86-64 Machine-Code Compiler & Zero-Libc Runtime, 3-Tier Sovereign Engine Contracts & Dual-Mode Differential Verifier, Non-Blocking SSOT Advisor, Decoupled 0-Import Leaf Micro-Kernels & Reuse Auditor, hardened Zero-Rust multi-core VM/JIT & capability sandbox, Ed25519 manifest binding, Multi-Core Resource Governor & DateTime/TZ/Codec kits, Columnar DataFrame + Read-Only SQL-Lite Engine, Micro-Profiler / DocGen / JSON Schema Validator, Real-Time OS Shield AV & Multi-Sensor HW RAPL/Power Probe, `PBW2` BitNet (`mul=0`) & `PBW1`/`PBZ2` Compression, Parallel Map-Reduce & HNSW-Lite ANN, 16-Shard BM25/RAG, Scoped Audited Lab Overrides, 64-Lang Synthetic DataGen, Visual Design System, Omni-Polyglot v4, all **24 Sovereign Pillars**, Complete `MSC2020 (00–97)` & `CAD`/`CIC` Proof Kernel, Stage-4 Zero-C self-hosting compilers, and public release hygiene.

---

## Key Verification Suites

```bash
# 0. Universal Smart & Isolated Test Runner (works on ANY .sapp project with headless DISPLAY, auto-cleaned TMPDIR & least-privilege sandbox):
pblang run tools/pbtest_isolated.sapp --allow-all -- --root . --workers 4 --changed --json
pblang run tools/pbflow.sapp -- test --workers 4

# 0b. Latest v5.16–v5.29 Sovereign Pure-PBLang Flagship Suites:
pblang run tests/v5290_stage4_magicdiv_rotl_avx2_multicore_and_pbmathlib217_test.sapp --allow-all
pblang run tests/v5280_stage4_inline_cmov_avx2_transpose_and_pbmathlib167_test.sapp --allow-all
pblang run tests/v5270_stage4_avx2_9gpr_tco_and_pbmathlib130_test.sapp --allow-all
pblang run tests/v5260_stage4_xmm_pin_and_lean4_auto_prover_test.sapp --allow-all
pblang run tests/v5250_extreme_perf_stage4_xmm_jit_simd_test.sapp --allow-all
pblang run tests/v5240_isolated_smart_test_runner_test.sapp --allow-all
pblang run tests/v5230_stage4_f64_sse2_and_3tier_contracts_test.sapp --allow-all
pblang run tests/v5220_decoupled_reuse_dedup_docs_test.sapp --allow-all
pblang run tests/v5200_dataframe_sql_prof_schema_test.sapp --allow-all
pblang run tests/v5190_realtime_av_rapl_bitnet_ckpt_test.sapp --allow-all
pblang run tests/v5180_parallel_hnsw_crypto_test.sapp --allow-all
pblang run tests/v5170_pbw_v2_nary_compress_gate_test.sapp --allow-all
pblang run tests/v5160_noophyon_pbw_v8_test.sapp --allow-all

# 1. v5.8–v5.15 Pure-PBLang Tooling, Polyglot v1–v4, Flow, Design, Perf, Overrides & Graph/Net Suites:
pblang run tests/v5150_graph_net_sharded_bm25_test.sapp --allow-all
pblang run tests/v5140_scoped_overrides_and_datagen_test.sapp --allow-all
pblang run tests/v5130_human_flow_guardrails_test.sapp --allow-all
pblang run tests/v5130_visual_design_ui_beauty_test.sapp --allow-all
pblang run tests/v5130_hw_peak_perf_stage4_test.sapp --allow-all
pblang run tests/v5120_bm25_formats_stage4_test.sapp --allow-all
pblang run tests/v5120_polyglot_v4_test.sapp --allow-all
pblang run tests/v5110_ergonomics_testing_web_test.sapp --allow-all
pblang run tests/v5100_ui_icon_math_dsp_test.sapp --allow-all
pblang run tests/v590_pure_pblang_cli_and_stage4_test.sapp --allow-all
pblang run tests/v580_runtime_ergonomics_bitnet_test.sapp --allow-all

# 2. Sovereign 24-Pillar, Zero-Rust Host VM & Stage-4 Zero-C Self-Hosting Suites:
pblang run tests/pblang_v500_all_24_pillars_test.sapp --allow-all
pblang run tests/stage4_pure_selfhost_runtime_test.sapp --allow-all
pblang run tests/zero_rust_vm_test.sapp --allow-all

# 3. Complete MSC2020 (00-97), Decidable CAD/Presburger, CIC Proof Kernel, Handwriting OCR & 8-Tab Studio:
pblang test tests/mathematics_omni_suite_test.sapp tests/math_interactive_omni_studio_test.sapp tests/universal_concept_cards_and_si_test.sapp tests/decidable_cic_hpc_handwriting_test.sapp tests/math_pure_foundations_test.sapp tests/math_complex_riemann_stochastic_test.sapp tests/math_interdisciplinary_world_canon_test.sapp

# 4. Native Compilers (ELF64 / PE32+ / <=32-bit), Hardware Governor, Smart Updater & Security/Privacy:
pblang run tests/path_b_native_sovereign_test.sapp --allow-all
pblang run tests/sub32_and_universal_devices_test.sapp --allow-all
pblang run tests/hardware_governor_and_studio_ui_test.sapp --allow-all
pblang run tests/smart_updater_test.sapp --allow-all
pblang run tests/algorithms_quantum_pqc_bio_test.sapp --allow-all
pblang run tests/safety_test.sapp --allow-all
pblang run tests/public_release_readiness_test.sapp --allow-all
```

---

## Directory Layout

### `v5.8.0 – v5.29.0` Modern Pure-PBLang Release Suites

| Path | Description |
| :--- | :--- |
| [v5290_stage4_magicdiv_rotl_avx2_multicore_and_pbmathlib217_test.sapp](v5290_stage4_magicdiv_rotl_avx2_multicore_and_pbmathlib217_test.sapp) | Verifies Stage-4 Universal Granlund-Montgomery Magic-Multiplier signed `/` & `%` (`d in [3,5,7,10,13,17,26,97,997,1000000]` across negative/zero/positive/50-bit), Hardware 32-bit `rol` + 32-bit modular add (RFC 8439 ChaCha20 1-round, 20-round & 100k quarter-round parity), SIB `disp8` folding + branchless `min3` `CMOV` chain (Levenshtein `200×200` + Dijkstra `V=100`), 256-bit AVX2 & hardware intrinsics (`s4_bytes_fill`, `s4_bytes_fill_linear`, `s4_bytes_fill_lut4` on `[0,1,31,32,65,4099]`, `s4_bytes_crc32_ieee` RFC `0xCBF43926` + 1 MiB, `s4_bytes_crc32c` Castagnoli `0xE3069283` + 1 MiB, `s4_f64_stencil5` `17×19` & `64×64×10`, `s4_f64_fft_stage` `N=64` & `N=1024`), 0-libc multi-core (`s4_nproc() in [1..64]`, `s4_parallel_gemm` across `1/2/4/8` threads on `64×64` & `128×128` + 5× repeat stability), Safe Overflow Mode, `5.29.0-stage4-pure` runtime, and `PBMathlib 217+` (`tac_positivity`, `tac_gcongr`, `tac_aesop_lite` valid + fail-closed, RSA `mod_pow` round-trip, Pell `17^2-2*12^2=1`, Mersenne `is_prime(524287)=1`, `sum i*(i+1)*(i+2)` induction, `Z/13Z` Field, `Z/10Z` Ring non-Field, `pbmathlib_auto_suite >= 180`, `tools/pbprove.sapp` `mathlib --json >= 217` with `0 sorry`, `positivity`/`gcongr`/`aesop`/`bench`/`demo`), manifests, audits, and zero OPSEC/temp residue (`50/50 PASS`). |
| [v5280_stage4_inline_cmov_avx2_transpose_and_pbmathlib167_test.sapp](v5280_stage4_inline_cmov_avx2_transpose_and_pbmathlib167_test.sapp) | Verifies Stage-4 Automatic Leaf Function Inlining (Spectral-Norm `N=100` `1274219` & `N=500` `1274224`, multi-arg helpers, non-inlined recursive/loop helpers), Branchless `CMOV` Lowering (dual-var & same-var, Binary Search 10k hits + misses + boundaries `0` and `N-1`), Loop-Invariant 64-bit Constant Hoisting (FNV-1a 1 MiB & ChaCha ARX quarter-round), Power-of-2 Multiply Strength Reduction (including negatives), Frame-Pointer-Free Recursive Prologues (`ack(3,6)==509`, `tak(18,12,6)==7`, `fib(28)==317811`), 256-bit AVX2+FMA & Bit-Op 0-Libc Intrinsics (`s4_f64_transpose` `13×17`/`33×65`/`128×128`, `s4_f64_matvec` `13×17`/`128×128`, `s4_bytes_count` `[0,1,31,32,33,1027]` + DNA GC-count, `s4_bytes_xor` round-trip `[0,1,31,32,65,1027]`, `s4_i64_popcnt`/`ctz`/`clz` + N-Queens `N=10` `724` solutions), Safe Overflow Mode, `5.28.0-stage4-pure` runtime, and `PBMathlib 167+` (`tac_contrapose`, `tac_exfalso`, `tac_congr`, Sophie Germain, Chebyshev $T_4$, Heron, Vieta cubic, 3-var Jensen, AM-GM-QM `calc`, Diffie-Hellman `mod_pow`, Mersenne `is_prime(8191)=1`, `Z/11Z` Field, `Z/8Z` Ring non-Field, `pbmathlib_auto_suite` `>= 130`, `tools/pbprove.sapp` `mathlib --json` `>= 167` with `0 sorry`, `contrapose`/`exfalso`/`congr`/`bench`), manifests, audits, and zero OPSEC/temp residue (`46/46 PASS`). |
| [v5270_stage4_avx2_9gpr_tco_and_pbmathlib130_test.sapp](v5270_stage4_avx2_9gpr_tco_and_pbmathlib130_test.sapp) | Verifies Stage-4 256-bit AVX2+FMA 0-libc vector intrinsics (`s4_f64_dot`, `s4_f64_sum`, `s4_f64_axpy`, `s4_f64_gemm` on unaligned lengths `[0, 1, 3, 5, 17, 1027]`, `100,000` dot, `13×17×11` & `64×64×64` GEMM), expanded 8–9 GPR register allocator, branchless conditional increments + Monte Carlo `100,000` parity, Leaf 8-GPR Prime Sieve `100,000`, N-Body `10,000` steps, Quicksort `10,000` + Binary Search, Mandelbrot `100×100`, true recursion (`tak(18,12,6)==7`, `ack(3,6)==509`) + constant-stack TCO (`sum_tail(100000,0)==5000050000`), Safe Overflow Mode (`set_overflow_check(true)`), `5.27.0-stage4-pure` static 0-libc runtime, and `PBMathlib 132+` (`tac_calc`, `tac_by_cases`, `tac_induction_poly`, classical linear algebra/inequalities/algebra, `pbmathlib_auto_suite` `>= 95`, `tools/pbprove.sapp` `mathlib --json` `>= 132` with `0 sorry`, `calc`/`by_cases`/`induct`/`bench`), manifests, audits, and zero OPSEC/temp residue (`42/42 PASS`). |
| [v5260_stage4_xmm_pin_and_lean4_auto_prover_test.sapp](v5260_stage4_xmm_pin_and_lean4_auto_prover_test.sapp) | Verifies Stage-4 Leaf XMM-Pinning (`xmm8..xmm15`, 2M Nilakantha `π`), `f64_gt`/`f64_ge`/`f64_min`/`f64_max` (negatives & NaN-safety), direct `if f64_gt/ge` branches, 0-libc native heap buffers (`s4_bytes_*` Prime Sieve `100,000` → `9592`, `s4_i64_*` Quicksort `10,000`, `s4_f64_*` dot product & Mandelbrot), true recursion `tak(18,12,6)==7`, Collatz `1..50,000==5025114`, `5.26.0-stage4-pure` runtime, and the 0-import Lean-4.36-Class Automated Theorem Prover (`sovereign_lean_auto_tactics.sapp` + `lean_cic_prover.sapp` + `tools/pbprove.sapp`: `grind`/`grind_lint`, `ring`, `omega`, `linarith`, `simp`/`simp?`, `norm_num`, `tauto`, `decide`, `verify_termination`, `verify_algebraic_laws`, `82+` theorems, `0 sorry`), manifests, audits, and zero OPSEC/temp residue (`40/40 PASS`). |
| [v5250_extreme_perf_stage4_xmm_jit_simd_test.sapp](v5250_extreme_perf_stage4_xmm_jit_simd_test.sapp) | Verifies Stage-4 Native x86-64 Direct XMM `f64` Expression Lowering (with caller-saved spill safety) & Exact Signed Power-of-2 `/` & `%` Strength Reduction, Stage-3 `OP_MOD` x64 JIT + `OP_DIV`/`OP_MOD` OSR, Builtin IC shadow invalidation, lazy `PbStr` hashing & `PbMapEntry` hash tags, zero-alloc RFC-8259 JSON, streaming `SHA-NI` SHA-256/HMAC, branchless AVX2+FMA `bitnet_matvec` & `f64buf_*`, lazy OpenCL `hpc_gemm`, `memchr`/`memcpy` `str_split`/`slice`/`str_join`, manifest parity, and zero OPSEC/temp residue (`36/36 PASS`). |
| [v5240_isolated_smart_test_runner_test.sapp](v5240_isolated_smart_test_runner_test.sapp) | Verifies the 0-import `stdlib/testing/sovereign_isolated_test_runner.sapp` engine, `tools/pbtest_isolated.sapp` CLI & `pbflow test`: least-privilege auto-sandbox classification & `// @test-caps:` overrides, headless `DISPLAY` unset isolation, auto-cleaned per-test `TMPDIR`, `tests/live/` default skip, isolated failure capture, `--workers 2`, `--strict-sandbox`, `--timeout 1` infinite-loop kill, post-run workspace hygiene checks, manifest parity, and zero OPSEC/temp residue (`32/32 PASS`). |
| [v5230_stage4_f64_sse2_and_3tier_contracts_test.sapp](v5230_stage4_f64_sse2_and_3tier_contracts_test.sapp) | Verifies Stage-4 Native IEEE-754 `f64`/SSE2 x86-64 machine code (all 13 `f64_*` intrinsics & static zero-libc ELF64 runtime), 3-Tier Sovereign Engine Contracts & real `sha256_pb` vs native differential verification, and Non-Blocking SSOT Advisor (`36/36 PASS`). |
| [v5220_decoupled_reuse_dedup_docs_test.sapp](v5220_decoupled_reuse_dedup_docs_test.sapp) | Verifies the 3 zero-import leaf micro-kernels (`binary_codec`, `text_primitives`, `cli_common`), flagship docstrings + `O(...)` complexity, `CHEATSHEET.md` path integrity, and `tools/pbreuse_audit.sapp --strict` (`36/36 PASS`). |
| `v5210_*` (`5.21.0` suites) | Verifies `v5.21.0` security/memory hardening (multi-bit capability masks, Ed25519 manifest binding, CLI sandbox lock, JIT `OP_NOT_EQ`, Micro-VM bounds, HTTP CRLF/redirect, `comptime` budget, multi-core `PBLANG_WORKERS`/`f64buf` `hpc_gemm`), Multi-Core Resource Governor (`stdlib/core/sovereign_multicore_resource_governor.sapp`), DateTime/TZ/Codec Kit (`stdlib/core/sovereign_datetime_tz_codec_kit.sapp`), BSD adapter, and `57/57` tool/SQLi fixes. |
| [v5200_dataframe_sql_prof_schema_test.sapp](v5200_dataframe_sql_prof_schema_test.sapp) | Verifies Columnar DataFrame (`df_select/filter/sort/group_agg/join/describe`), Fail-Closed Read-Only SQL-Lite (`8/8` SQLi/DDL vectors rejected), Micro-Profiler, API DocGen, and recursive JSON Schema validator (`36/36 PASS`). |
| [v5190_realtime_av_rapl_bitnet_ckpt_test.sapp](v5190_realtime_av_rapl_bitnet_ckpt_test.sapp) | Verifies Real-Time OS Shield AV (5-layer disk scanner, `/proc` + TCP auditor, SHA-256 Quarantine Vault), Multi-Sensor HW RAPL/Battery probe, and Fail-Closed `PBW2-BITNET-CKPT` (`mul=0`) loader (`36/36 PASS`). |
| [v5180_parallel_hnsw_crypto_test.sapp](v5180_parallel_hnsw_crypto_test.sapp) | Verifies Deterministic Parallel Map-Reduce, Multi-Layer HNSW-Lite ANN (`100%` Recall@5), bounded Ring Buffer/EventBus, and RFC-4231/5869/6962 HMAC/HKDF/Merkle proofs (`36/36 PASS`). |
| [v5170_pbw_v2_nary_compress_gate_test.sapp](v5170_pbw_v2_nary_compress_gate_test.sapp) | Verifies `PBZ2` on-the-fly compression, adaptive N-ary/ND tensors, Smart Model Gate, Anti-Tamper RAPL, and Class 7–9 DNA/Neuromorphic/OpenQASM codecs (`36/36 PASS`). |
| [v5160_noophyon_pbw_v8_test.sapp](v5160_noophyon_pbw_v8_test.sapp) | Verifies `PBW1` 2-bit ternary tensor store, 64D bilingual EN↔EL Matryoshka embedder, Linux RAPL probe, and `3:1` Hybrid DeltaNet/MLA/BitNet Micro-LLM (`34/34 PASS`). |
| [v5150_graph_net_sharded_bm25_test.sapp](v5150_graph_net_sharded_bm25_test.sapp) | Verifies Graph/A\*/Kruskal MST/Toposort/LCS/Knapsack DP kit, IPv4/CIDR/HTTP-smuggling/Cron/Log kit, and 16-shard instant cold-start BM25 (`32/32 PASS`). |
| [v5140_scoped_overrides_and_datagen_test.sapp](v5140_scoped_overrides_and_datagen_test.sapp) | Verifies `authorized_lab` scoped TTL/SHA-256 hash-chained overrides and 64-language / 28-script / 12-modality Synthetic Data Generator + Quality Gate (`32/32 PASS`). |
| [v5130_human_flow_guardrails_test.sapp](v5130_human_flow_guardrails_test.sapp) | Verifies `stdlib/easy.sapp`, `sovereign_human_guardrails.sapp`, and `tools/pbflow.sapp` (`30/30 PASS`). |
| [v5130_visual_design_ui_beauty_test.sapp](v5130_visual_design_ui_beauty_test.sapp) | Verifies 10 WCAG 2.1 AAA themes, damped spring motion, responsive layout solver, 3-target renderer, and `tools/pbdesign.sapp` (`30/30 PASS`). |
| [v5130_hw_peak_perf_stage4_test.sapp](v5130_hw_peak_perf_stage4_test.sapp) | Verifies SIMD `f64buf_*`, BitNet `mul=0`, SHA-256 throughput, `tools/pbperf.sapp`, and Stage-4 Zero-C `profile` (`28/28 PASS`). |
| [v5120_bm25_formats_stage4_test.sapp](v5120_bm25_formats_stage4_test.sapp) & [v5120_polyglot_v4_test.sapp](v5120_polyglot_v4_test.sapp) | Verifies bilingual BM25/RRF RAG, TOML/YAML/INI/Markdown/XML codecs, Stage-4 `hash`, and Omni-Polyglot v4 (`156` families / `92` native engines). |
| [v5110_ergonomics_testing_web_test.sapp](v5110_ergonomics_testing_web_test.sapp), [v5110_polyglot_v3_test.sapp](v5110_polyglot_v3_test.sapp), [v5110_prob_data_stage4_test.sapp](v5110_prob_data_stage4_test.sapp) & [v5110_science_security_workflow_test.sapp](v5110_science_security_workflow_test.sapp) | Verifies Prelude v5.11, Sovereign Test Suite, Web/API kit, Probabilistic Bayes, Dataset Pipeline, Physics/Units/Chem, Zero-Trust kit, DateTime/Workflow, and Omni-Polyglot v3. |
| [v5100_polyglot_batch_and_engines_test.sapp](v5100_polyglot_batch_and_engines_test.sapp) & [v5100_ui_icon_math_dsp_test.sapp](v5100_ui_icon_math_dsp_test.sapp) | Verifies Omni-Polyglot v2 batch transpiler, UI Icon/Theme Kit, and Linear Algebra/DSP stdlib. |
| [v590_polyglot_universal_upgrade_test.sapp](v590_polyglot_universal_upgrade_test.sapp), [v590_pure_pblang_cli_and_stage4_test.sapp](v590_pure_pblang_cli_and_stage4_test.sapp) & [v590_stdlib_ai_collections_test.sapp](v590_stdlib_ai_collections_test.sapp) | Verifies Omni-Polyglot v1, Pure-PBLang CLI tools (`pbdoctor`, `pblint`, `pbbench`), Stage-4 runtime, and AI/Collections stdlib. |
| [v580_builtins_sync_audit_test.sapp](v580_builtins_sync_audit_test.sapp), [v580_prelude_and_universal_adapter_test.sapp](v580_prelude_and_universal_adapter_test.sapp) & [v580_runtime_ergonomics_bitnet_test.sapp](v580_runtime_ergonomics_bitnet_test.sapp) | Verifies `475+` builtins sync audit, Prelude, Universal OS/Device Adapter, and native `f64buf_*` / BitNet ergonomics. |

### Core Foundation, Mathematics, Compilers & Security Suites

| Path | Description |
| :--- | :--- |
| [pblang_v500_all_24_pillars_test.sapp](pblang_v500_all_24_pillars_test.sapp) | Verifies all **24 Sovereign Pure-PBLang (`.sapp`) Pillars** (`VAL_I64`, `64 KiB` slab GC/`@region`, green fibers, Stage-4 SSA/SIMD/RV64, Zero-OpenSSL TLS 1.3 + `X25519MLKEM768` + QUIC, `@gpu` SPIR-V/WGSL/PTX, `@constant_time`/`@zeroize`, `SipHash-1-3`, linear PikeVM regex, Landlock/Seccomp, ACID `PBDB`, DEFLATE/Zstd/LZ4, time-travel `DAP`, Modbus/CAN/FIDO2/PKCS#11 — `81/81 PASS`). |
| [stage4_pure_selfhost_runtime_test.sapp](stage4_pure_selfhost_runtime_test.sapp) | Verifies the Stage-4 Zero-C / Zero-GLIBC static ELF64 pure-PBLang runtime (`9/9 PASS`). |
| [zero_rust_vm_test.sapp](zero_rust_vm_test.sapp) | Verifies the Zero-Rust Host VM (`runtime_stage3/`), `.sapp -> .pbck` compilation, closures, GC, SQLite, HTTP, `PBLZREXE` bundling, and `--sandbox`. |
| [mathematics_omni_suite_test.sapp](mathematics_omni_suite_test.sapp) | Verifies the unified `stdlib/mathematics.sapp` facade, Risch–Liouville integration, parametric & limit indeterminacies, `AdaptiveMathGovernor`, and `@math`/`@wolfram` polyglot (`61/61 PASS`). |
| [math_interactive_omni_studio_test.sapp](math_interactive_omni_studio_test.sapp) | Verifies custom functions, real-time sliders, PhotoMath 2D OCR, `0D–ND` Omni-Dimensional Grapher, and 8-tab Native `gfx*` Math Studio (`55/55 PASS`). |
| [universal_concept_cards_and_si_test.sapp](universal_concept_cards_and_si_test.sapp) | Verifies Universal 10-Domain Interactive Concept Cards, Symbolic 9D SI + Currency + Information Algebra, and exact $\mathbb{Q}$ Buckingham $\Pi$ solver (`103/103 PASS`). |
| [decidable_cic_hpc_handwriting_test.sapp](decidable_cic_hpc_handwriting_test.sapp) | Verifies Tarski–Collins–Hong `CAD`, Cooper `Presburger`, Diophantine `LLL`, De Bruijn `CIC` Proof Kernel & `PBLib`, Handwritten 2D Math OCR, and `1M`-DOF PDE/GEMM/FFT HPC. |
| [math_pure_foundations_test.sapp](math_pure_foundations_test.sapp), [math_complex_riemann_stochastic_test.sapp](math_complex_riemann_stochastic_test.sapp) & [math_interdisciplinary_world_canon_test.sapp](math_interdisciplinary_world_canon_test.sapp) | Verifies Set/Lattice/Category/Galois/Gröbner/Homology, Complex/Riemann/SDE/FEM, and all `63` `MSC2020` divisions (`481/481 PASS`). |
| [path_b_native_sovereign_test.sapp](path_b_native_sovereign_test.sapp) & [sub32_and_universal_devices_test.sapp](sub32_and_universal_devices_test.sapp) | Verifies 3-stage native `ELF64` self-hosting fixed-point, `x64-dyn` FFI, Windows `PE32+`, and `<= 32-bit` / `16-bit` / `8-bit` native codegen. |
| [hardware_governor_and_studio_ui_test.sapp](hardware_governor_and_studio_ui_test.sapp) | Verifies CPU/GPU/NPU/RAM hardware probing, zero-idle frame pacing, EL/EN explainability, and WCAG AAA Sovereign Studio UI (`76/76 PASS`). |
| [smart_updater_test.sapp](smart_updater_test.sapp) | Verifies `pblang update` across `self`, `pblang.toml` workspaces, `.sapp` scripts, archives, `.bak` rollback, and privacy guards (`75/75 PASS`). |
| [algorithms_quantum_pqc_bio_test.sapp](algorithms_quantum_pqc_bio_test.sapp) | Verifies all 24 algorithms, statevector Grover/VQE + QPU payloads, DNA bioinformatics, and NIST FIPS 202/203 `ML-KEM-768` (`53/53 PASS`). |
| [safety_test.sapp](safety_test.sapp) & [public_release_readiness_test.sapp](public_release_readiness_test.sapp) | Verifies spatial/temporal/arithmetic memory safety, supply-chain defense, TLS 1.3 PEM inspection, zero-leak privacy audit, and multi-backend parity (`72/72 PASS`). |
| [omni_bench_test.sapp](omni_bench_test.sapp) | Verifies synthetic architectural/toolchain catalog models (`measured_live: false`, `50/50 PASS`). |
| `semantics/` | Focused `.sapp` tests covering parser, typechecker, bytecode VM, C99 transpiler, ARM64/x64/PE32+/WASM codegen, crypto, SQL, HTTP, and stdlib modules. |
| `fixtures/` & `tooling/` | UI, reader, and embedded hardware export fixtures. |
