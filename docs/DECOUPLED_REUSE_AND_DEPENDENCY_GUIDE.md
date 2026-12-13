# Decoupled Reuse & Dependency Guide (`PBLang 6.5.0`)

> **Goal:** Maximize code reuse across `stdlib/` and `tools/` **without** creating tangled dependency webs, cyclic imports, fragile relative paths, or heavy transitive load overhead.

---

## 1. The 3-Tier Reuse Hierarchy

PBLang `6.5.0` (`PB-NooGraph Total Sweep — All OS & All Devices`) organizes reusable functionality into three explicit tiers. Always pick the **lowest tier** that satisfies your need:

| Tier | What Lives Here | Transitive Imports | Typical Examples |
| :--- | :--- | :---: | :--- |
| **Tier 1 — VM Native Builtins** | Hot-path primitives implemented directly in the Stage-3 runtime (x64 JIT `OP_MOD`/OSR, lazy `PbStr` hashing, shadow-invalidated Builtin IC, zero-alloc JSON, streaming `SHA-NI` SHA-256, branchless AVX2+FMA `bitnet_matvec`/`f64buf_*`, lazy OpenCL `hpc_gemm`) and Stage-4 `v6.5.0` Total-Sweep x86-64 (cached BMI1/LZCNT + AVX-512VL/AVX2 affine bitops, 5/10-GPR leaf pinning, 8-way prefetch `s4_i64_bsearch_batch` & `s4_bytes_bloom_probe_batch`, 32px `s4_bytes_boxblur3x3`, 128B `s4_bytes_find_sub`, AVX-512VL/Harley-Seal CSA `s4_bytes_popcnt`, and **6 new composable 0-libc primitives** `s4_i64_fill_mod_affine`, `s4_f64_mandelbrot_row`, `s4_bytes_base64_enc`, `s4_f64_gelu_vec`, `s4_i64_merge_sorted`, `s4_f64_cosine_sim`, plus all `v6.0–v6.4` intrinsics: `s4_f64_quad_rational_sum`, `s4_i64_minmax_sum`, `s4_i64_filter_gt_count`, `s4_f64_softmax_rows`, `s4_i64_bfs_csr`, `s4_bytes_levenshtein`, `s4_i64_dijkstra_dense`, `s4_f64_nbody_step`, `s4_i64_ctz`/`clz`/`popcnt`, `s4_f64_fill_mod_affine`, `s4_f64_spmv_csr`, `s4_parallel_for`, `s4_bytes_count_transitions`, `s4_bytes_hamming_u8`, `s4_f64_rot2_strided`, `s4_i64_floyd_allpairs`, `s4_f64_map_fma`, `s4_f64_quad_hits`, `s4_f64_cnd_vec`, `s4_bytes_find_u8`, `s4_i64_min_add_row`, `s4_f64_rot2`, `s4_f64_fir_conv`, `s4_bytes_adler32`, `s4_bytes_sobel3x3`, `s4_f64_layernorm_relu`, `s4_i64_groupby_sum`, `s4_i64_radix_sort32`, `s4_bytes_crc32_ieee`/`crc32c`, `s4_f64_stencil5`/`fft_stage`, `s4_nproc`, `s4_parallel_gemm`, `s4_f64_dot`/`sum`/`axpy`/`gemm`/`transpose`/`matvec`, `s4_bytes_count`/`xor`) | `0` | `sha256`, `hmac_sha256`, `constant_time_eq`, `json_parse`, `json_stringify`, `num_clamp`, `array_contains`, `map_get`, `map_keys`, `str_replace_all`, `f64buf_*`, `hpc_gemm`, `bitnet_matvec`, `spawn`/`join_all` |
| **Tier 2 — 0-Import Leaf Micro-Kernels** | Small, pure-PBLang shared building blocks with **strictly zero `import(...)` statements** | `0` | `stdlib:compiler/pb_noograph_core.sapp` (`PB-NooGraph v6.5.0` E-Graph equality saturation, 8 universal silicon profiles `ng_supported_profiles`, Total-Sweep pass planner `ng_plan_total_sweep_passes` with Harley-Seal CSA & bounded `[2..128 MiB]` THP, work-stealing parallel & SIMD planner `ng_plan_parallel_and_simd`, binary size budget planner `ng_binary_size_budget_plan`, SIMD/Unroll/THP planner `ng_plan_simd_and_memory`, zero-allocation stream/loop deforestation fusion `ng_fuse_pipeline`), `stdlib:compiler/pb_noograph_security_fabric.sapp` (All 5 Anti-TOCTOU Laws + Aggregate Total-Sweep Certifier `ng_certify_total_sweep` + 5-Axis Zero-Loss Dominance Gate `ng_verify_zero_loss_dominance` + Full Multi-Resource Telemetry Auditor `ng_full_resource_telemetry_audit` + All-10-Backend Router `ng_backend_matrix_plan` + Cross-OS Multi-Resource Budget Governor `ng_resource_budget_plan` across 8 OS targets + 6-Class CWE Hardening Auditor `ng_audit_cwe_hardening`), `stdlib:math/sovereign_lean_auto_tactics.sapp` (Landmark `PBMathlib 507/507` Lean-4.36-class automated tactics & proof-carrying IR engine: `tac_verify_base64_len`, `tac_verify_cosine_cauchy`, `tac_verify_harley_seal_popcnt`, `tac_verify_myers_dp`, `tac_verify_worksteal_partition`, `tac_verify_softmax_simplex`, `tac_verify_size_monotonic`, `tac_verify_bitop_bounds`, `tac_verify_csr_bounds`, `tac_verify_unroll_equiv`, `tac_verify_simd_lane_bounds`, `tac_abbrev_ring`, `tac_polyrith`, `tac_decide_range`, `tac_verify_cost_monotonic`, `tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `tac_grind`, `tac_ring`, `tac_omega`, `tac_linarith`, `tac_nlinarith`), `stdlib:core/sovereign_engine_contracts.sapp`, `stdlib:testing/sovereign_isolated_test_runner.sapp`, `stdlib:core/binary_codec.sapp`, `stdlib:core/text_primitives.sapp`, `stdlib:core/cli_common.sapp`, `stdlib:civil_date.sapp` |
| **Tier 3 — Domain Single-Source-of-Truth & Thin Compatibility Shims** | Rich, cohesive domain engines (preferring `0` or leaf-only imports) plus thin delegating shims where legacy names exist | `0`–`1` | `stdlib:easy.sapp`, `stdlib:prelude.sapp`, `stdlib:core/sovereign_datetime_tz_codec_kit.sapp`, `stdlib:core/sovereign_multicore_resource_governor.sapp`, `stdlib:runtime/sovereign_parallel_stream_engine.sapp`, `stdlib:data/sovereign_dataframe_sql_engine.sapp`, `stdlib:security/sovereign_realtime_shield_av.sapp`, `stdlib:security/sovereign_human_guardrails.sapp`, `stdlib:ai/sovereign_bitnet_checkpoint_loader.sapp` |

### Golden Rules of Decoupled Reuse

1. **Never pull a full-stack engine for a single primitive.** Need Post-LLVM E-Graph equality saturation across 8 silicon profiles, Total-Sweep pass planning (`ng_plan_total_sweep_passes`), work-stealing parallel/SIMD planning (`ng_plan_parallel_and_simd`), binary size budget planning (`ng_binary_size_budget_plan`), or zero-allocation stream deforestation? Import `stdlib:compiler/pb_noograph_core.sapp` (`0` imports). Need aggregate Total-Sweep supremacy certification (`ng_certify_total_sweep`), 5-axis zero-loss dominance verification (`ng_verify_zero_loss_dominance`), full multi-resource telemetry auditing (`ng_full_resource_telemetry_audit`), All-10-Backend routing (`ng_backend_matrix_plan`), Cross-OS resource governance (`ng_resource_budget_plan`), 6-class CWE hardening (`ng_audit_cwe_hardening`), Anti-TOCTOU snapshot leases, atomic epoch `PB-Fabric` routing, strict `W^X` dispatch, `Secret<T>` constant-time auditing, or monotonic differential gating? Import `stdlib:compiler/pb_noograph_security_fabric.sapp` (`0` imports) or run `tools/pbnoograph.sapp`. Need Landmark `PBMathlib 507/507` Lean-4.36-class automated theorem proving or compiler proof-carrying IR verification (`verify_base64`/`verify_cosine`/`verify_harley_seal`/`verify_myers`/`verify_worksteal`/`verify_softmax`/`verify_size`/`verify_bitop`/`verify_csr`/`verify_unroll`/`verify_simd_bounds`/`abbrev_ring`/`polyrith`/`decide_range`/`verify_monotonic`/`push_neg`/`linear_combination`/`proof_carry`/`positivity`/`gcongr`/`aesop_lite`/`grind`/`ring`/`omega`/`linarith`/`nlinarith`)? Import `stdlib:math/sovereign_lean_auto_tactics.sapp` or run `tools/pbprove.sapp`. Need LE/BE packing (`binary_codec`), ASCII/escape/edit-distance (`text_primitives`), CLI args/boxes (`cli_common`), 3-Tier engine contracts (`sovereign_engine_contracts`), or universal smart isolated tests (`sovereign_isolated_test_runner`)? Always import the 0-import leaf directly.
2. **Always use canonical static `import("stdlib:...")` paths.** Never write `import("stdlib/...")`, `import("../...")`, or dynamic `import("stdlib:" + name)`. Canonical `stdlib:` paths work uniformly in `--sandbox`, installed binaries, and static dependency graphs.
3. **Keep the import graph strictly acyclic (DAG).** Leaf micro-kernels must have **0** `import()` calls (`in-degree >= 0, out-degree == 0`), so any module at any layer can import them without ever risking a cycle.
4. **Preserve zero-stdlib portability for freestanding/initrd/WASI modules.** Flagship modules like `easy.sapp`, `prelude.sapp`, `pb_noograph_*`, and `sovereign_*` intentionally maintain zero external `import()` calls so they run standalone even with `PBLANG_STDLIB_DIR` unset.

---

## 2. `PBLang 6.5.0` Deduplication & Single-Source-of-Truth Map

| Duplicated Pattern Before `5.22`–`6.5` | Canonical Single Source of Truth (`6.5.0`) | Reuse Pattern |
| :--- | :--- | :--- |
| Ad-hoc pass-order peephole rewrites, allocating multi-pass stream pipelines, per-OS/per-backend/total-sweep/parallel/dominance/THP/size/telemetry heuristics, and unchecked TOCTOU/CWE/RWX/taint guards | `stdlib:compiler/pb_noograph_core.sapp` + `stdlib:compiler/pb_noograph_security_fabric.sapp` + `tools/pbnoograph.sapp` | Two 0-import leaf compiler/security engines (`ng_supported_profiles`, `ng_optimize_expr`, `ng_fuse_pipeline`, `ng_plan_total_sweep_passes`, `ng_certify_total_sweep`, `ng_plan_parallel_and_simd`, `ng_verify_zero_loss_dominance`, `ng_plan_simd_and_memory`, `ng_binary_size_budget_plan`, `ng_full_resource_telemetry_audit`, `ng_backend_matrix_plan`, `ng_resource_budget_plan`, `ng_audit_cwe_hardening`, `ng_snapshot_slice`, `ng_verify_disjoint_lease`, `ng_clamp_index_spectre_safe`, `ng_fabric_plan_epoch`/`exec_epoch`, `ng_wx_dispatch_*`, `ng_secret_*`, `ng_monotonic_diff_gate`, `ng_audit_all_toctou_laws`) |
| Fragmented ad-hoc algebraic/arithmetic/propositional/inductive proof checks & unverified compiler IR/Base64/Cauchy-Schwarz/Harley-Seal/Myers/work-steal/softmax/size/bitop/CSR/SIMD/unroll/cost obligations | `stdlib:math/sovereign_lean_auto_tactics.sapp` + `tools/pbprove.sapp` | 0-import leaf automated theorem prover & proof-carrying IR engine (`tac_verify_base64_len`, `tac_verify_cosine_cauchy`, `tac_verify_harley_seal_popcnt`, `tac_verify_myers_dp`, `tac_verify_worksteal_partition`, `tac_verify_softmax_simplex`, `tac_verify_size_monotonic`, `tac_verify_bitop_bounds`, `tac_verify_csr_bounds`, `tac_verify_unroll_equiv`, `tac_verify_simd_lane_bounds`, `tac_abbrev_ring`, `tac_polyrith`, `tac_decide_range`, `tac_verify_cost_monotonic`, `tac_push_neg`, `tac_linear_combination`, `tac_proof_carry_ir`, `tac_positivity`, `tac_gcongr`, `tac_aesop_lite`, `tac_contrapose`, `tac_exfalso`, `tac_congr`, `tac_calc`, `tac_by_cases`, `tac_induction_poly`, `tac_grind`, `grind_lint`, `tac_ring`, `tac_field_simp`, `tac_omega`, `tac_linarith`, `tac_nlinarith`, `tac_simp`/`tac_simp_query`, `tac_norm_num`, `tac_tauto`, `tac_decide`, `verify_termination`, `verify_algebraic_laws`, **`507` theorems, `0 sorry`**) |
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

| Artifact / Layer | Language | Mandatory Linked Libraries | Optional Lazy `dlopen` | Subprocess / Shell-Out | Status in `6.5.0` |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Stage-3 Host Runtime (`pblang`)** | Pure C99 (`runtime_stage3/`, `0` C LOC changed in `v6.5.0`) | **`libc.so.6` + `libm.so.6` ONLY** | OpenSSL, SQLite3, X11, FreeType, zlib, OpenCL (lazy `zr_ocl_get()` in `hpc_gemm` avoids ~90 MB cold OpenCL RSS on CPU path) | **`0` `system()` / `popen()`** | Active production host VM/JIT/CLI (`0` Rust / `0` `_ZN` symbols; x64 JIT `OP_MOD`/OSR, lazy `PbStr` hash, Builtin IC, AVX2+FMA, runtime `SHA-NI`) |
| **Stage-4 Native Runtime, Cross-OS 2nd-Wave Emitters & `PB-NooGraph` (`sovereign_pure_runtime` + `codegen_*` + `pb_noograph_*`)** | 100% Pure `PBLang` (`stdlib/devtools/sovereign_pure_runtime.sapp`, `stdlib/native/codegen_x64.sapp`, `stdlib/native/codegen_pe64.sapp`, `stdlib/native/codegen_arm64.sapp`, `stdlib/native/codegen_sub32.sapp`, `stdlib/codegen_wasm.sapp`, `stdlib/compiler/pb_noograph_core.sapp`, `stdlib/compiler/pb_noograph_security_fabric.sapp`) | **`0` C, `0` Rust, `0` libc, `0` `.so`** (direct Linux x86-64 syscalls + **Stage-4 `v6.5.0` Total-Sweep x86-64** [cached BMI1/LZCNT + AVX-512VL/AVX2 affine bitops, 5/10-GPR leaf pinning, 8-way prefetch `bsearch_batch` & `bloom_probe_batch`, 32px `boxblur3x3`, 128B `find_sub`, AVX-512VL/Harley-Seal CSA `bytes_popcnt`, and 6 new composable 0-libc primitives; `ELF_MIN 199 B/364 B/367 B`, `sovereign_pure_runtime` `131,459 B`, `0` `RWE` strict `W^X`] + **Universal Cross-OS & Cross-ISA 2nd-Wave Strict-`W^X` Emitters**: Windows PE64 in-place `[rbp+disp8]`/branchless `CMOV`/inverted loops/`NX_COMPAT=1`/`0 RWX`, ARM64 ELF64 & macOS Mach-O `CSEL`/`CBZ`/`CBNZ`/inverted loops/`0 RWX`, all 7 Sub-32 targets inverted loops & peepholes/`0 RWX`, WASM32 `select`/`i64.rotl`/LICM/bottom-tested loops `5.27×` vs V8 JS) | None | None | Active static ELF64 (`6.5.0-stage4-pure`, `131,459 B`, `bench-f64`, `doctor --json` `"native_f64_sse2":true`) + cross-OS emitters |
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
