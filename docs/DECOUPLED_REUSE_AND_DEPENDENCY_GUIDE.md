# Decoupled Reuse & Dependency Guide (`PBLang 6.3.0`)

> **Goal:** Maximize code reuse across `stdlib/` and `tools/` **without** creating tangled dependency webs, cyclic imports, fragile relative paths, or heavy transitive load overhead.

---

## 1. The 3-Tier Reuse Hierarchy

PBLang `6.3.0` (`Stage-4 Compact-ELF/Inline-BitOps/Unroll4/AVX2-SpMV, PB-NooGraph Size/Telemetry & PBMathlib 405+`) organizes reusable functionality into three explicit tiers. Always pick the **lowest tier** that satisfies your need:

| Tier | What Lives Here | Transitive Imports | Typical Examples |
| :--- | :--- | :---: | :--- |
| **Tier 1 — VM Native Builtins** | Hot-path primitives implemented directly in the Stage-3 runtime (x64 JIT `OP_MOD`/OSR, lazy `PbStr` hashing, shadow-invalidated Builtin IC, zero-alloc JSON, streaming `SHA-NI` SHA-256, branchless AVX2+FMA `bitnet_matvec`/`f64buf_*`, lazy OpenCL `hpc_gemm`) and Stage-4 `v6.3.0` native x86-64 Compact Encoding (`mov32`/`disp8`/`.rodata` string-pool dedup/shared `__pb_s4_mmap_thp`, `0` RWX strict `W^X`), Inline Hardware BitOps (`s4_i64_ctz`, `s4_i64_clz`, cached-fast `s4_i64_popcnt`), Universal `4×` Counted-Loop Unroller, Direct XMM Ops, 8-Wide Floyd-Warshall & 3 New Composable 0-Libc AVX2+FMA Primitives (`s4_f64_fill_mod_affine`, `s4_f64_spmv_csr`, `s4_bytes_find_sub`, plus THP `MADV_HUGEPAGE >= 2 MiB`, `s4_bytes_count_transitions`, `s4_bytes_hamming_u8`, `s4_f64_rot2_strided`, `s4_i64_floyd_allpairs`, `s4_f64_map_fma`, `s4_f64_quad_hits`, `s4_f64_cnd_vec`, Cached-CPUID, 1-Insn GPR/ARX & Direct XMM Accumulate, Branchless FP64 Select, 128 B/iter 4× AVX2 `s4_bytes_find_u8`, `s4_i64_min_add_row`, `s4_f64_rot2`, `s4_f64_fir_conv`, `s4_bytes_adler32`, Multi-Statement Leaf Auto-Inlining, Local Constant Propagation, FP64 Constant Folding/LICM, `s4_bytes_sobel3x3`, `s4_f64_layernorm_relu`, `s4_i64_groupby_sum`, `s4_i64_radix_sort32`, Granlund-Montgomery Magic-Div, 32-bit `rol`/`ror`, SIB `disp8`, `min3`/`max3` `CMOV`, `s4_bytes_fill/fill_linear/fill_lut4/crc32_ieee/crc32c`, `s4_f64_stencil5/fft_stage`, `s4_nproc`, `s4_parallel_gemm`, `s4_parallel_for`, `s4_f64_dot/sum/axpy/gemm/transpose/matvec`, `s4_bytes_count/xor`, 8–9 GPR allocator, TCO & Leaf XMM-Pinned `f64`) | `0` | `sha256`, `hmac_sha256`, `constant_time_eq`, `json_parse`, `json_stringify`, `num_clamp`, `array_contains`, `map_get`, `map_keys`, `str_replace_all`, `f64buf_*`, `hpc_gemm`, `bitnet_matvec`, `spawn`/`join_all` |
| **Tier 2 — 0-Import Leaf Micro-Kernels** | Small, pure-PBLang shared building blocks with **strictly zero `import(...)` statements** | `0` | `stdlib:compiler/pb_noograph_core.sapp` (`PB-NooGraph v6.3.0` E-Graph equality saturation, 8 universal silicon profiles `ng_supported_profiles`, binary size budget planner `ng_binary_size_budget_plan`, SIMD/Unroll/THP planner `ng_plan_simd_and_memory`, zero-allocation stream/loop deforestation fusion `ng_fuse_pipeline`), `stdlib:compiler/pb_noograph_security_fabric.sapp` (All 5 Anti-TOCTOU Laws + Full Multi-Resource Telemetry Auditor `ng_full_resource_telemetry_audit` + All-10-Backend Router `ng_backend_matrix_plan` + Cross-OS Multi-Resource Budget Governor `ng_resource_budget_plan` across 8 OS targets + 6-Class CWE Hardening Auditor `ng_audit_cwe_hardening`: `ng_snapshot_slice`, `ng_verify_disjoint_lease`, `ng_clamp_index_spectre_safe`, `ng_fabric_snapshot_telemetry`, `ng_fabric_plan_epoch`, `ng_fabric_exec_epoch`, `ng_wx_dispatch_init/select/mutate_attempt`, `ng_secret_wrap/audit_ir/taint_propagate/downgrade_attempt/zeroize`, `ng_monotonic_diff_gate`, `ng_audit_all_toctou_laws`), `stdlib:math/sovereign_lean_auto_tactics.sapp` (`PBMathlib 405+` Lean-4.36-class automated tactics & proof-carrying IR engine: `tac_verify_size_monotonic`, `tac_verify_bitop_bounds`, `tac_verify_csr_bounds`, `tac_verify_unroll_equiv`, `tac_verify_simd_lane_bounds`, `tac_abbrev_ring`, `tac_polyrith`, `tac_decide_range`, `tac_verify_cost_monotonic`, `tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `tac_contrapose`, `tac_exfalso`, `tac_congr`, `tac_calc`, `tac_by_cases`, `tac_induction_poly`, `tac_grind`, `grind_lint`, `tac_ring`, `tac_field_simp`, `tac_omega`, `tac_linarith`, `tac_nlinarith`, `tac_simp`, `tac_simp_query`, `tac_norm_num`, `tac_tauto`, `tac_decide`, `verify_termination`, `verify_algebraic_laws`), `stdlib:core/sovereign_engine_contracts.sapp`, `stdlib:testing/sovereign_isolated_test_runner.sapp`, `stdlib:core/binary_codec.sapp`, `stdlib:core/text_primitives.sapp`, `stdlib:core/cli_common.sapp`, `stdlib:civil_date.sapp` |
| **Tier 3 — Domain Single-Source-of-Truth & Thin Compatibility Shims** | Rich, cohesive domain engines (preferring `0` or leaf-only imports) plus thin delegating shims where legacy names exist | `0`–`1` | `stdlib:easy.sapp`, `stdlib:prelude.sapp`, `stdlib:core/sovereign_datetime_tz_codec_kit.sapp`, `stdlib:core/sovereign_multicore_resource_governor.sapp`, `stdlib:runtime/sovereign_parallel_stream_engine.sapp`, `stdlib:data/sovereign_dataframe_sql_engine.sapp`, `stdlib:security/sovereign_realtime_shield_av.sapp`, `stdlib:security/sovereign_human_guardrails.sapp`, `stdlib:ai/sovereign_bitnet_checkpoint_loader.sapp` |

### Golden Rules of Decoupled Reuse

1. **Never pull a full-stack engine for a single primitive.** Need Post-LLVM E-Graph equality saturation across 8 silicon profiles, binary size budget planning (`ng_binary_size_budget_plan`), SIMD/THP memory planning (`ng_plan_simd_and_memory`), or zero-allocation stream deforestation? Import `stdlib:compiler/pb_noograph_core.sapp` (`0` imports). Need full multi-resource telemetry auditing (`ng_full_resource_telemetry_audit`), All-10-Backend routing (`ng_backend_matrix_plan`), Cross-OS resource governance (`ng_resource_budget_plan`), 6-class CWE hardening (`ng_audit_cwe_hardening`), Anti-TOCTOU snapshot leases, atomic epoch `PB-Fabric` routing, strict `W^X` dispatch, `Secret<T>` constant-time auditing, or monotonic differential gating? Import `stdlib:compiler/pb_noograph_security_fabric.sapp` (`0` imports) or run `tools/pbnoograph.sapp`. Need `PBMathlib 405+` Lean-4.36-class automated theorem proving or compiler proof-carrying IR verification (`verify_size_monotonic`/`verify_bitop_bounds`/`verify_csr_bounds`/`verify_unroll_equiv`/`verify_simd_lane_bounds`/`abbrev_ring`/`polyrith`/`decide_range`/`verify_cost_monotonic`/`push_neg`/`linear_combination`/`proof_carry_ir`/`positivity`/`gcongr`/`aesop_lite`/`grind`/`ring`/`omega`/`linarith`/`nlinarith`)? Import `stdlib:math/sovereign_lean_auto_tactics.sapp` or run `tools/pbprove.sapp`. Need LE/BE packing (`binary_codec`), ASCII/escape/edit-distance (`text_primitives`), CLI args/boxes (`cli_common`), 3-Tier engine contracts (`sovereign_engine_contracts`), or universal smart isolated tests (`sovereign_isolated_test_runner`)? Always import the 0-import leaf directly.
2. **Always use canonical static `import("stdlib:...")` paths.** Never write `import("stdlib/...")`, `import("../...")`, or dynamic `import("stdlib:" + name)`. Canonical `stdlib:` paths work uniformly in `--sandbox`, installed binaries, and static dependency graphs.
3. **Keep the import graph strictly acyclic (DAG).** Leaf micro-kernels must have **0** `import()` calls (`in-degree >= 0, out-degree == 0`), so any module at any layer can import them without ever risking a cycle.
4. **Preserve zero-stdlib portability for freestanding/initrd/WASI modules.** Flagship modules like `easy.sapp`, `prelude.sapp`, `pb_noograph_*`, and `sovereign_*` intentionally maintain zero external `import()` calls so they run standalone even with `PBLANG_STDLIB_DIR` unset.

---

## 2. `PBLang 6.3.0` Deduplication & Single-Source-of-Truth Map

| Duplicated Pattern Before `5.22`–`6.3` | Canonical Single Source of Truth (`6.3.0`) | Reuse Pattern |
| :--- | :--- | :--- |
| Ad-hoc pass-order peephole rewrites, allocating multi-pass stream pipelines, per-OS/per-backend/THP/size/telemetry resource heuristics, and unchecked TOCTOU/CWE/RWX/taint guards | `stdlib:compiler/pb_noograph_core.sapp` + `stdlib:compiler/pb_noograph_security_fabric.sapp` + `tools/pbnoograph.sapp` | Two 0-import leaf compiler/security engines (`ng_supported_profiles`, `ng_optimize_expr`, `ng_fuse_pipeline`, `ng_plan_simd_and_memory`, `ng_binary_size_budget_plan`, `ng_full_resource_telemetry_audit`, `ng_backend_matrix_plan`, `ng_resource_budget_plan`, `ng_audit_cwe_hardening`, `ng_snapshot_slice`, `ng_verify_disjoint_lease`, `ng_clamp_index_spectre_safe`, `ng_fabric_plan_epoch`/`exec_epoch`, `ng_wx_dispatch_*`, `ng_secret_*`, `ng_monotonic_diff_gate`, `ng_audit_all_toctou_laws`) |
| Fragmented ad-hoc algebraic/arithmetic/propositional/inductive proof checks & unverified compiler IR/size/bitop/CSR/SIMD/unroll/cost obligations | `stdlib:math/sovereign_lean_auto_tactics.sapp` + `tools/pbprove.sapp` | 0-import leaf automated theorem prover & proof-carrying IR engine (`tac_verify_size_monotonic`, `tac_verify_bitop_bounds`, `tac_verify_csr_bounds`, `tac_verify_unroll_equiv`, `tac_verify_simd_lane_bounds`, `tac_abbrev_ring`, `tac_polyrith`, `tac_decide_range`, `tac_verify_cost_monotonic`, `tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `tac_contrapose`, `tac_exfalso`, `tac_congr`, `tac_calc`, `tac_by_cases`, `tac_induction_poly`, `tac_grind`, `grind_lint`, `tac_ring`, `tac_field_simp`, `tac_omega`, `tac_linarith`, `tac_nlinarith`, `tac_simp`/`tac_simp_query`, `tac_norm_num`, `tac_tauto`, `tac_decide`, `verify_termination`, `verify_algebraic_laws`, `405` theorems, `0 sorry`) |
| Ad-hoc per-project test scripts running with ambient `--allow-all`, leaking `DISPLAY` or `/tmp` residue, or mutating the workspace | `stdlib:testing/sovereign_isolated_test_runner.sapp` + `tools/pbtest_isolated.sapp` + `pbflow test` | 0-import leaf engine (least-privilege auto-sandbox classification, `// @test-caps:` overrides, headless `DISPLAY` unset, auto-cleaned per-test `TMPDIR`, `--changed`, `--workers N`, post-run hygiene verification) |
| Ad-hoc try/catch wrappers, unverified pure-vs-accel divergence & undocumented engine tiers | `stdlib:core/sovereign_engine_contracts.sapp` | 0-import leaf micro-kernel (`tier_catalog`, `tier_lookup`, `fault_contain`, `dual_mode_exec`, `contract_verify_engine`, `values_equivalent`) |
| Repeated LE/BE `u16`/`u32`/`u64` packers, hex encode/decode & byte appends across codecs/tools | `stdlib:core/binary_codec.sapp` | 0-import leaf micro-kernel (`read_u{16,32,64}_{le,be}`, `put_u{16,32,64}_{le,be}`, `bytes_to_hex`, `hex_to_bytes`, `append_bytes`) |
| Repeated ASCII digit/hex/alnum checks, `pad2`, HTML/JSON escaping & Levenshtein DP | `stdlib:core/text_primitives.sapp` | 0-import leaf micro-kernel (`is_digit`, `is_hex_digit`, `is_alnum`, `pad2`, `pad_left`, `pad_right`, `escape_html`, `escape_json`, `levenshtein_distance`) |
| Repeated CLI arg normalization, `NO_COLOR`/`COLUMNS` detection, ANSI stripping & uniform Unicode boxes across `tools/*.sapp` | `stdlib:core/cli_common.sapp` | 0-import leaf micro-kernel (`cli_user_args`, `cli_fail`, `cli_is_regular_file`, `cli_term_width`, `cli_color_enabled`, `cli_strip_ansi`, `cli_box_render`) |
| Civil calendar math duplicated between date modules | `stdlib:civil_date.sapp` (leaf) + `stdlib:core/sovereign_datetime_tz_codec_kit.sapp` (full RFC-3339/IANA TZ) | Leaf for bare Gregorian math; full kit for RFC-3339, DST timezones, Base32/64URL/58 & globs |
| `stdlib:easy.sapp` vs `stdlib:prelude.sapp` ambiguity | Both documented with clear scope headers | `easy.sapp` for everyday I/O, CSV/config, EN+EL BM25, redact & TUI; `prelude.sapp` for `ok`/`err`/`some`/`none`, functional combinators & formatters |
| Legacy overlapping modules (`math` / `quantum` / `digest` / `heap` / `bootstrap` / `date`) | Thin canonical forwarding shims & unified canonical `stdlib:` imports | Preserves 100% backwards-compatible exports while eliminating divergent duplicate logic |
| Two synthetic data modules (`ai/` vs `data/`) | Explicit domain distinction in docs & `CHEATSHEET.md` | `stdlib:ai/sovereign_synthetic_data_generator.sapp` (ML training curricula) vs `stdlib:data/sovereign_synthetic_data_generator.sapp` (64-lang / 28-script / 12-modality QA datasets) |

---

## 3. Runtime & Build Dependency Truth Table

PBLang maintains strict honesty about every runtime, native binary, and archived workspace in the repository:

| Artifact / Layer | Language | Mandatory Linked Libraries | Optional Lazy `dlopen` | Subprocess / Shell-Out | Status in `6.3.0` |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Stage-3 Host Runtime (`pblang`)** | Pure C99 (`runtime_stage3/`, `0` C LOC changed in `v6.3.0`) | **`libc.so.6` + `libm.so.6` ONLY** | OpenSSL, SQLite3, X11, FreeType, zlib, OpenCL (lazy `zr_ocl_get()` in `hpc_gemm` avoids ~90 MB cold OpenCL RSS on CPU path) | **`0` `system()` / `popen()`** | Active production host VM/JIT/CLI (`0` Rust / `0` `_ZN` symbols; x64 JIT `OP_MOD`/OSR, lazy `PbStr` hash, Builtin IC, AVX2+FMA, runtime `SHA-NI`) |
| **Stage-4 Native Runtime & `PB-NooGraph` / Compact-ELF / Inline-BitOps / Unroll4 / AVX2 / Multi-Core Emitter (`sovereign_pure_runtime` + `codegen_x64` + `pb_noograph_*`)** | 100% Pure `PBLang` (`stdlib/devtools/sovereign_pure_runtime.sapp`, `stdlib/native/codegen_x64.sapp`, `stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`) | **`0` C, `0` Rust, `0` libc, `0` `.so`** (direct Linux x86-64 syscalls + **Stage-4 `v6.3.0` Compact x86-64 Encoding [`mov32`/`disp8`/`.rodata` string-pool dedup/shared `__pb_s4_mmap_thp`: `ELF_MIN 367 B`, `ELF_ALLOC3 538 B`, `sovereign_pure_runtime` `130,018 B`, `0` `RWE` strict `W^X`], Inline Hardware BitOps [`s4_i64_ctz`, `s4_i64_clz`, cached-fast `s4_i64_popcnt`], Universal `4×` Counted-Loop Unroller, Direct XMM Ops, 8-Wide Floyd-Warshall & 3 New Composable 0-Libc AVX2+FMA Primitives [`s4_f64_fill_mod_affine`, `s4_f64_spmv_csr`, `s4_bytes_find_sub`]**, plus THP `MADV_HUGEPAGE >= 2 MiB`, `s4_bytes_count_transitions`, `s4_bytes_hamming_u8`, `s4_f64_rot2_strided`, `s4_i64_floyd_allpairs`, `s4_f64_map_fma`, `s4_f64_quad_hits`, `s4_f64_cnd_vec`, Cached-CPUID, 1-Insn GPR/ARX & Direct XMM Accumulate, Branchless FP64 Select, 128 B/iter 4× `s4_bytes_find_u8`, `s4_i64_min_add_row`, `s4_f64_rot2`, `s4_f64_fir_conv`, `s4_bytes_adler32`, Multi-Statement Leaf Auto-Inlining, Local Constant Propagation, FP64 Constant Folding/LICM, `s4_bytes_sobel3x3`/`s4_f64_layernorm_relu`/`s4_i64_groupby_sum`/`s4_i64_radix_sort32`, Granlund-Montgomery Magic-Div, 32-bit `rol`/`ror`, SIB `disp8`, `min3`/`max3` `CMOV`, 256-bit AVX2+FMA / SSE4.2 CRC32C / Stencil5 / FFT & Zero-Libc Linux `clone`+`futex` Multi-Core, 8–9 GPR Allocator, TCO & Leaf XMM-Pinning) | None | None | Active static ELF64 (`6.3.0-stage4-pure`, `130,018 B`, `bench-f64`, `doctor --json` `"native_f64_sse2":true`) |
| **Stdlib & CLI Tooling (`stdlib/`, `tools/`)** | 100% Pure `PBLang` (`.sapp`) | None | None | None (except explicit tool invocations via `proc_spawn_wait`) | Active (`61` pure `.sapp` tools including `tools/pbnoograph.sapp` & `tools/pbprove.sapp`) |
| **Legacy Rust Workspace (`crates/`, `Cargo.toml`)** | Rust (archived reference) | Standard Cargo crates when manually built | — | — | Archived reference only; **not** required or linked by `pblang` |

---

## 4. Auditing Any Codebase With `tools/pbreuse_audit.sapp`

Use the built-in 100% Pure-`PBLang` reuse and dependency auditor to verify zero circular imports, zero fragile relative/`stdlib/` paths, and zero broken `stdlib:` references in `CHEATSHEET.md`:

```bash
# Human-readable summary report
pblang run tools/pbreuse_audit.sapp --allow-all

# Machine-readable JSON report for CI gates
pblang run tools/pbreuse_audit.sapp --allow-all -- --json --strict
```

Expected healthy invariants:
- `cycles == 0` — strictly acyclic module graph across `stdlib/` and `tools/`
- `fragile == 0` — zero non-canonical `"stdlib/..."` or `"../..."` imports
- `cheatsheet_broken == 0` — every `stdlib:...sapp` path referenced in [`CHEATSHEET.md`](../CHEATSHEET.md) exists on disk
- `pblang check` (`0 error(s), 0 warning(s)`) & `pblang lint` (`0 error(s), 0 warning(s)`) clean across all leaf micro-kernels and flagship modules

### 4b. Smart Non-Blocking SSOT & Duplication Advisor (`pblang lint` + `sovereign_ssot_advisor.sapp`)

To prevent copy-paste drift across any project **without restricting** standalone or experimental code, `stdlib:devtools/sovereign_ssot_advisor.sapp` (`0` imports, `~0.04 ms/file`) runs automatically inside `pblang lint` as a **non-blocking advisory pass**:

- **Default (`pblang lint file.sapp`):** Emits crisp `[ssot-hint:...]` suggestions (`SSOT_BUILTIN_SHADOW`, `SSOT_LEAF_PRIMITIVE`, `SSOT_FRAGILE_IMPORT`, `SSOT_HIGH_COUPLING`, `SSOT_CROSS_FILE_DUP`) while keeping exit code `0` (`LINT OK`).
- **Intentional standalone suppression pragmas:**
  - `// @standalone-ssot` — marks a whole file (e.g., boot initrd or embedded runtime) as intentionally self-contained.
  - `// @allow-dup` or `// @allow-dup:<RULE_ID>` — suppresses a specific hint on the next line/function.
- **CLI flags:** `--no-ssot` silences advisory hints; `--strict-ssot` enables opt-in CI enforcement.

### 4c. 3-Tier Sovereign Engine Strategy & `stdlib:core/sovereign_engine_contracts.sapp`

Enforced programmatically via the 0-import leaf contract library **`stdlib:core/sovereign_engine_contracts.sapp`** (`tier_catalog`, `tier_lookup`, `fault_contain`, `dual_mode_exec`, `contract_verify_engine`, `values_equivalent`):

1. **Tier 1 — Core Sovereign (`TIER_1_SOVEREIGN`, 100% Pure `PBLang`, Single Source of Truth):** Stage-4 Native Compiler & Runtime (with hardware IEEE-754 `f64`/SSE2 emission), `PBDB` + Tri-Vector/HNSW, `Noophyon` BitNet b1.58 AI, 2D/Framebuffer UI, Security/Sandbox/Shield AV, SSOT Advisor, and 0-Import Leaf Micro-Kernels (`sovereign_engine_contracts`, `binary_codec`, `text_primitives`, `cli_common`, `civil_date`).
2. **Tier 2 — Dual-Mode Contract Engines (`TIER_2_DUAL_MODE`, Pure-`PBLang` API + Optional HW/OS Acceleration):** Crypto/SHA-256/TLS, Compression, Dense FP64 GEMM, GPU/OpenCL/Vulkan, SQL wire drivers — executed via `dual_mode_exec(engine_id, "pure" | "accel" | "differential", pure_fn, accel_fn, input, opts)` with automatic blast-isolated fallback to `pure_fn` when an accelerator is absent or throws, and fail-closed differential parity checking (`eps`-tolerant) that rejects corrupted accelerator outputs and safely returns `pure_value`.
3. **Tier 3 — Clean-Room Isolation Boundaries (`TIER_3_ISOLATION`):** Commercial full Web Browser engines (35M+ LOC) and proprietary GPU kernel drivers stay isolated behind clean-room readers, CDR pipelines, and OS sandboxes.

---

## 5. Related References

- [`CHEATSHEET.md`](../CHEATSHEET.md) — Single-page syntax, reuse matrix, hardware recipes & pitfall guide
- [`docs/README.md`](README.md) — Full documentation hub
- [`docs/Execution_pipeline.md`](Execution_pipeline.md) — Stage-3 VM/JIT and Stage-4 Zero-C architecture
- [`docs/Lockfile_contract.md`](Lockfile_contract.md) — Content-addressed `pblang.lock` & supply-chain verification
