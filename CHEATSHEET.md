# PBLang Cheat Sheet (for Humans & LLMs)

> **Version:** `PBLang 6.5.0` (`PB-NooGraph Total Sweep — All OS & All Devices`) · **File extension:** `.sapp` · **Zero external runtime dependencies**  
> Designed as a single-page, high-signal reference so both **human developers** and **LLMs / AI coding agents** can write idiomatic, decoupled, compile-clean `.sapp` code on the first try.

---

## 1. CLI Essentials

```bash
pblang run app.sapp                         # Execute a .sapp program
pblang run app.sapp --sandbox               # Execute in capability sandbox (stdlib only, no host I/O)
pblang -e 'println(6 * 7);'                 # Evaluate inline PBLang code
pblang repl                                 # Launch interactive REPL
pblang check app.sapp                       # Static type, safety & @nogc check (0 errors = ready)
pblang lint app.sapp                        # Pure-PBLang strict static lint + Levenshtein hints (tools/pblint.sapp)
pblang test tests/                          # Run test suite (--coverage for HTML/JSON coverage)
pblang run --allow-all tools/pbnoograph.sapp -- demo --json          # PB-NooGraph v6.5.0 (Total-Sweep Plan, Certify Sweep, Parallel Plan, 5-Axis Dominance, Size Audit, Telemetry, SIMD/THP Plan, All 10 Backends, 8 Silicon Profiles, 0-B Fusion, 5 Anti-TOCTOU Laws, 6-Class CWE Audit)
pblang run --allow-all tools/pbnoograph.sapp -- sweep-plan --json    # Total-Sweep Pass Planner across 8 Silicon Profiles (GPR pinning 5/8/4/2, BMI1/LZCNT, Harley-Seal CSA >= 256B, bounded 2..128 MiB THP, 8-way prefetch, universal loop inversion)
pblang run --allow-all tools/pbnoograph.sapp -- certify-sweep --json # Aggregate Total-Sweep Supremacy Certifier (wall/RSS/binary wins, strict W^X all_zero_rwx=true, rwx_pages=0, frozen=true)
pblang run --allow-all tools/pbnoograph.sapp -- parallel-plan --json # Work-Stealing lock xadd Parallel & SIMD Planner across 8 Silicon Profiles (bounded 2..64 MiB THP, hoisted POPCNT, 14 Stage-4 v6.4 primitives)
pblang run --allow-all tools/pbnoograph.sapp -- dominance --json     # 5-Axis Zero-Loss Dominance Gate (wall_ms/rss_kb/minor_faults/binary_bytes/energy_mj, strict W^X rwx_pages=0, frozen=true)
pblang run --allow-all tools/pbnoograph.sapp -- size-audit --json    # Binary Size Budget Planner & Live Stage-4 Compact ELF Audit across 8 Silicon Profiles (monotonic_zero_bloat)
pblang run --allow-all tools/pbnoograph.sapp -- telemetry --json     # Full Multi-Resource Telemetry Auditor (live /proc, thermal, energy_mj_est, strict W^X rwx_pages=0)
pblang run --allow-all tools/pbnoograph.sapp -- simd-plan --json     # Stage-4 THP (>= 2 MiB), Unroll & Composable SIMD Kernel Planner across 8 Silicon Profiles
pblang run --allow-all tools/pbnoograph.sapp -- backends --json      # All-10-Backend Router (strict W^X, rwx_pages=0, frozen=true, anti-TOCTOU epoch locked)
pblang run --allow-all tools/pbnoograph.sapp -- resources --json     # Universal Cross-OS (8 OS targets) CPU/RAM/Storage/Energy Resource Governor
pblang run --allow-all tools/pbnoograph.sapp -- audit-cwe --json     # 6-Class Non-TOCTOU CWE Hardening Audit (CWE-208/226/190/20/787/693)
pblang run --allow-all tools/pbnoograph.sapp -- audit-toctou --json  # Dedicated adversarial All 5 Anti-TOCTOU Laws audit
pblang run tools/pbprove.sapp -- mathlib --json  # Landmark PBMathlib 507/507 Lean-4.36-class prover (507 verified theorems, 0 sorry)
pblang run tools/pbprove.sapp -- verify_base64 52428800 69905068 --json # RFC-4648 Base64 exact output length & CWE-787 buffer-overflow freedom certificate
pblang run tools/pbprove.sapp -- verify_cosine "(a1*b1+a2*b2)^2" "a1^2+a2^2" "b1^2+b2^2" --json # Cauchy-Schwarz unit-interval certificate (concrete omega & 2D/3D SOS nlinarith)
pblang run tools/pbprove.sapp -- verify_harley_seal 67108864 268435456 --json # AVX2 Harley-Seal 256B CSA block+tail & CWE-125-free bit-count certificate
pblang run tools/pbprove.sapp -- verify_myers 2000 2000 1846 --json  # Myers 64-bit bit-parallel DP metric & CWE-125 word-coverage certificate
pblang run tools/pbprove.sapp -- verify_worksteal 1500 4 8 --json    # Lock-free lock xadd work-stealing disjoint partition CWE-362 certificate
pblang run tools/pbprove.sapp -- verify_softmax 512 true --json      # Fused AVX2 softmax max-shift stability & simplex certificate
pblang run tools/pbprove.sapp -- bench --json    # Automated tactic latency benchmark (verify_base64/verify_cosine/verify_harley_seal/verify_myers/verify_worksteal/verify_softmax/verify_size/verify_bitop/verify_csr/verify_unroll/verify_simd_bounds/abbrev_ring/polyrith/decide_range/verify_monotonic/push_neg/linear_combination/proof_carry/positivity/gcongr/aesop/grind/ring/omega/linarith/nlinarith/simp/norm_num/tauto/decide)
pblang run tools/pbtest_isolated.sapp --allow-all -- --root . --workers 4 --changed --json  # Smart isolated least-privilege test runner
pblang run tools/pbflow.sapp -- test --workers 4   # Human-first isolated test runner via pbflow (headless DISPLAY, auto-cleaned TMPDIR)
pblang fmt --write app.sapp                 # Format .sapp source files
pblang build app.sapp -o app --aot-native   # Build standalone native executable
pblang build app.sapp --target wasm         # Cross-compile (x64, pe64, arm64, wasm, android-apk, rv32, ...)
pblang lsp                                  # Start JSON-RPC 2.0 Language Server
pblang doctor --json                        # Pure-PBLang runtime/SIMD/hardware diagnostics (tools/pbdoctor.sapp)
pblang run tools/pbreuse_audit.sapp --allow-all -- --json  # Audit stdlib/tools import graph, cycles & fragile paths
pblang run tools/pbflow.sapp -- guide       # Human-first scaffolding, isolated test, lab_audit, override-demo & privacy audit
pblang run tools/pbdesign.sapp -- themes    # Sovereign Visual Design System (10 AAA themes, TUI/HTML/DrawList)
pblang run tools/pbperf.sapp -- bench       # Hardware-near-peak SIMD/BitNet/SHA-256 speed profiler & advisor
pblang run tools/pbbench.sapp -- --self     # Pure-PBLang micro-benchmark runner (min/avg/median/p95/ops_sec)
```

---

## 2. Core Syntax at a Glance

### Variables, Primitives & Collections

```pblang
let x = 42;                              // Mutable variable (64-bit int)
let pi = 3.14159;                        // 64-bit float
let ok = true;                           // Boolean: true | false | nil
let name = "PBLang";                     // UTF-8 string

let nums = [1, 2, 3];                    // Dynamic array
push(nums, 4);                           // Append element
let n = len(nums);                       // Length of array, string, or map

let cfg = map{                           // IMPORTANT: Maps ALWAYS use map{ ... }!
    host: "127.0.0.1",
    port: 8080,
    tls: true
};
cfg["port"] = 8443;                      // Index read/write
let has_tls = map_has(cfg, "tls");       // Key membership check
let port = map_get(cfg, "port", 443);    // Safe default lookup (never throws!)
let ks = map_keys(cfg);                  // Array of keys
```

### Functions, Default Arguments & Closures

```pblang
fn greet(who, excited = false) {
    let suffix = if excited { "!" } else { "." };
    return "Hello, " + str(who) + suffix;
}

fn make_adder(base) {
    return fn(delta) { return base + delta; };
}

let add10 = make_adder(10);
println(greet("World", true));           // Hello, World!
println(add10(32));                      // 42
```

### Control Flow (`if` Expression, `while`, `for`, `match`)

```pblang
// if can be used as a statement OR an expression
let label = if x > 10 { "high" } else { "low" };

let i = 0;
while i < len(nums) {
    if nums[i] == 2 { i = i + 1; continue; }
    println(nums[i]);
    i = i + 1;
}

// Logical operators are words: and, or, not
if ok and not (x == 0) {
    println("ready");
}
```

### Error Handling (`try / catch` & Expression-Form `try`)

```pblang
// Expression-form fallback (idiomatic & concise)
let raw = try fs_read("config.json") catch "{}";
let parsed = try json_parse(raw) catch map{};

// Statement-form try / catch
try {
    assert(x > 0, "x must be positive");
} catch err {
    println("Caught: " + str(err));
}
```

### Modules (`import` & `export`)

```pblang
// math_utils.sapp
let VERSION = "1.0.0";
fn square(v) { return v * v; }
export VERSION, square;
```

```pblang
// main.sapp — ALWAYS use canonical `stdlib:...` for standard library imports!
let MU  = import("math_utils.sapp");               // Local workspace module
let BC  = import("stdlib:core/binary_codec.sapp"); // 0-import leaf micro-kernel
let Pre = import("stdlib:prelude.sapp");           // Functional & monadic prelude
let M   = import("stdlib:math.sapp");              // Standard math library
println(MU.square(7));                             // 49
```

---

## 3. Essential Built-In Functions

| Category | Built-ins |
| :--- | :--- |
| **I/O & Debug** | `println(v)`, `eprintln(v)`, `print v;`, `assert(cond, msg)` |
| **Types & Strings** | `str(v)`, `to_int(v)`, `to_float(v)`, `len(v)`, `is_map(v)`, `is_array(v)`, `is_string(v)`, `str_trim(s)`, `str_trim_start(s)`, `str_trim_end(s)`, `str_lower(s)`, `str_upper(s)`, `str_split(s, sep)`, `str_lines(s)`, `str_slice(s, start, end)`, `str_replace(s, old, new)`, `str_replace_all(s, old, new)`, `str_contains(s, sub)`, `str_starts_with(s, pre)`, `str_ends_with(s, suf)`, `str_index_of(s, sub)`, `str_last_index_of(s, sub)`, `str_count(s, sub)`, `str_reverse(s)`, `chr(cp)`, `ord(s)` |
| **Bytes & UTF-8** | `str_to_bytes(s)`, `bytes_to_str(arr)`, `bytes_new(n)`, `bytes_concat(a, b)`, `bytes_xor(a, b)`, `bytes_fill(n, b)`, `bytes_index_of(hay, nd)`, `bytes_to_array(b)` |
| **Arrays & Maps** | `push(arr, v)`, `pop(arr)`, `array_contains(a, v)`, `array_index_of(a, v)`, `array_reverse(a)`, `array_slice(a, s, e)`, `array_concat(a, b)`, `array_fill(n, v)`, `array_clone(a)`, `map_has(m, k)`, `map_get(m, k, def)`, `map_keys(m)`, `map_values(m)`, `map_entries(m)`, `map_merge(a, b)`, `map_clone(m)` |
| **Math, Vector & BitNet** | `num_floor`, `num_ceil`, `num_abs`, `num_sqrt`, `num_clamp`, `num_lerp`, `num_round_dec`, `num_sign`, `num_isfinite`, `num_isnan`, `num_hypot`, `sin`, `cos`, `time_ms()`, `clock()`, `f64buf_from_array/to_array/add/sub/mul/scale/axpy/norm/cosine/softmax/rms_norm/argmax/matvec`, `hpc_gemm`, `bitnet_pack_ternary`, `bitnet_matvec` (`mul=0`) |
| **Concurrency** | `spawn(fn() { ... })`, `join(handle)`, `join_all(handles)` |
| **JSON & Crypto** | `json_parse(s)`, `json_stringify(v)`, `sha256(v)`, `sha512(v)`, `hmac_sha256(k, m)`, `constant_time_eq(a, b)`, `csprng_hex(n)` |
| **Filesystem & OS** | `fs_exists(p)`, `fs_stat(p)`, `fs_is_file(p)`, `fs_is_dir(p)`, `fs_size(p)`, `fs_read(p)`, `fs_write(p, s)`, `fs_read_bytes(p)`, `fs_write_bytes(p, arr)`, `fs_remove(p)`, `fs_listdir(dir)` (alias `fs_list`), `fs_temp_dir()`, `os_pid()`, `hardware_probe()` |
| **Process & Env** | `env_get(k)`, `os_args()`, `proc_spawn_wait(bin, argv)`, `os_exit(code)` |
| **Native FFI** | `ffi_load(lib)`, `ffi_call_typed(handle, sym, sig, args)` |

---

## 4. Decoupled Reuse Without Heavy Coupling (Builtin → 0-Import Leaf → Full Engine)

Choose the **lightest tier** that solves your task so modules stay fast, auditable, and free of cyclic or transitive bloat (see [`docs/DECOUPLED_REUSE_AND_DEPENDENCY_GUIDE.md`](docs/DECOUPLED_REUSE_AND_DEPENDENCY_GUIDE.md)):

| Tier | Coupling & Load Cost | When to Use | Canonical Entrypoints |
| :--- | :--- | :--- | :--- |
| **Tier 1: Zero-Cost VM Builtins** | `0` imports · native C/SIMD speed | Everyday hashing, JSON, clamping, array/map queries, contiguous SIMD math | `sha256()`, `json_parse()`, `num_clamp()`, `array_contains()`, `map_keys()`, `f64buf_*`, `hpc_gemm()`, `bitnet_matvec()` |
| **Tier 2: 0-Import Leaf Micro-Kernels** | `1` leaf import · `0` transitive deps | **`PB-NooGraph v6.5.0`** 8-Silicon E-Graph equality saturation (`ng_supported_profiles`), Total-Sweep Pass Planner (`ng_plan_total_sweep_passes` with Harley-Seal CSA & bounded `2..128 MiB` THP), Aggregate Total-Sweep Supremacy Certifier (`ng_certify_total_sweep`), Work-Stealing Parallel & SIMD Planner (`ng_plan_parallel_and_simd`), 5-Axis Zero-Loss Dominance Gate (`ng_verify_zero_loss_dominance`), Binary Size Budget Planner (`ng_binary_size_budget_plan`), Full Multi-Resource Telemetry Auditor (`ng_full_resource_telemetry_audit`), Stage-4 SIMD/Unroll/THP planner (`ng_plan_simd_and_memory`), All-10-Backend Router (`ng_backend_matrix_plan`), Cross-OS Multi-Resource Budget Governor (`ng_resource_budget_plan` across 8 OS targets), 0-B stream deforestation fusion, All 5 Anti-TOCTOU Laws & 6-Class CWE Hardening Auditor (`ng_audit_cwe_hardening`), Landmark `PBMathlib 507/507` Lean-4.36-class automated theorem proving & proof-carrying IR (`verify_base64_len`/`verify_cosine_cauchy`/`verify_harley_seal_popcnt`/`verify_myers_dp`/`verify_worksteal_partition`/`verify_softmax_simplex`/`verify_size_monotonic`/`verify_bitop_bounds`/`verify_csr_bounds`/`verify_unroll_equiv`/`verify_simd_lane_bounds`/`abbrev_ring`/`polyrith`/`decide_range`/`verify_cost_monotonic`/`push_neg`/`linear_combination`/`proof_carry_ir`/`positivity`/`gcongr`/`aesop_lite`/`grind`/`ring`/`omega`/`linarith`/`nlinarith`), 3-Tier engine contracts, smart isolated least-privilege test runner, binary wire framing, ASCII/escape/edit-distance helpers, CLI args/boxes, civil dates | `stdlib:compiler/pb_noograph_core.sapp` · `stdlib:compiler/pb_noograph_security_fabric.sapp` · `stdlib:math/sovereign_lean_auto_tactics.sapp` · `stdlib:core/sovereign_engine_contracts.sapp` · `stdlib:testing/sovereign_isolated_test_runner.sapp` · `stdlib:core/binary_codec.sapp` · `stdlib:core/text_primitives.sapp` · `stdlib:core/cli_common.sapp` · `stdlib:civil_date.sapp` |
| **Tier 3A: Ergonomic / Functional Layers** | `1` self-contained `0`-import module | Batteries-included files/CSV/config/BM25/redact/TUI (`easy.sapp`) vs monadic `ok`/`err`/combinators/formatters (`prelude.sapp`) | `stdlib:easy.sapp` vs `stdlib:prelude.sapp` |
| **Tier 3B: Full-Stack Domain Engines** | `0`-import domain engines (no cross-engine tangle) | Full RFC-3339/IANA TZ/Base32/58/Glob, multi-core governance/rate-limiting, SQL-Lite DataFrames, B-Tree/LRU/Deque collections, synthetic data generation | `stdlib:core/sovereign_datetime_tz_codec_kit.sapp` · `stdlib:core/sovereign_multicore_resource_governor.sapp` · `stdlib:data/sovereign_dataframe_sql_engine.sapp` · `stdlib:collections/sovereign_collections.sapp` |
| **Tier 3C: Disambiguating Similar Names** | Pick exact domain engine — never import both blindly | `ai/sovereign_synthetic_data_generator.sapp` = ML training/curriculum corpus generator (`AI`-focused); `data/sovereign_synthetic_data_generator.sapp` = universal 64-lang / 28-script / 12-modality structured dataset & `sdg_audit_quality` generator | `stdlib:ai/sovereign_synthetic_data_generator.sapp` vs `stdlib:data/sovereign_synthetic_data_generator.sapp` |

---

## 5. Honest Architecture & Dependencies Truth Table

| Runtime / Layer | Source Location | Static / Linked Dependencies | Optional Lazy `dlopen` | Rust / Shell-Out |
| :--- | :--- | :--- | :--- | :--- |
| **Stage-3 Host Runtime (`pblang`)** | `runtime_stage3/` (Pure C99 host VM + x64 JIT/OSR + AVX2/FMA/SHA-NI + CLI; `0` C LOC changed in `v6.5.0`) | **ONLY `libc.so.6` + `libm.so.6`** (`ldd` verified) | OpenSSL, SQLite3, X11, FreeType, zlib, OpenCL (lazy `zr_ocl_get()` avoids ~90 MB cold RSS on CPU `hpc_gemm`) | **`0` Rust** (`0` `_ZN` symbols in active `pblang`), **`0` `system()` / `popen()`** |
| **Stage-4 Native ELF64, Cross-OS 2nd-Wave Emitters & `PB-NooGraph` (`sovereign_pure_runtime` + `codegen_*` + `pb_noograph_*`)** | `stdlib/devtools/sovereign_pure_runtime.sapp` · `stdlib/native/codegen_x64.sapp` · `stdlib/native/codegen_pe64.sapp` · `stdlib/native/codegen_arm64.sapp` · `stdlib/native/codegen_sub32.sapp` · `stdlib/codegen_wasm.sapp` · `stdlib/compiler/pb_noograph_core.sapp` · `stdlib/compiler/pb_noograph_security_fabric.sapp` | **`0` C, `0` Rust, `0` libc, `0` `.so`** (static x86-64 ELF64 `6.5.0-stage4-pure` `131,459 B` + **`PB-NooGraph v6.5.0`** Total-Sweep Pass Planner / Aggregate Certifier / Work-Stealing Parallel & SIMD Planner / 5-Axis Dominance Gate / Binary Size Budget Planner / Full Multi-Resource Telemetry Auditor / All-10-Backend Router / 8-Silicon E-Graph / Cross-OS Resource Governor / 0-B Deforestation / 5 Anti-TOCTOU Laws & 6-Class CWE Auditor + **Stage-4 `v6.5.0` Total-Sweep x86-64**: cached BMI1/LZCNT + AVX-512VL/AVX2 affine bitops, 5/10-GPR leaf pinning, 8-way prefetch `bsearch_batch` & `bloom_probe_batch`, 32px `boxblur3x3`, 128B `find_sub`, AVX-512VL/Harley-Seal CSA `bytes_popcnt`, 6 new composable 0-libc primitives, `0` `RWE` strict `W^X` + **Universal Cross-OS 2nd-Wave Strict-`W^X` Optimizers**: Windows PE64 in-place `[rbp+disp8]`/branchless `CMOV`/inverted loops/`NX_COMPAT=1`/`0 RWX`, Linux/macOS ARM64 `CSEL`/`CBZ`/`CBNZ`/inverted loops/`0 RWX`, all 7 Sub-32 targets inverted loops & peepholes/`0 RWX`, WASM32 `select`/`i64.rotl`/LICM/bottom-tested loops `5.27×` vs V8 JS) | None (100% freestanding static native/WASM) | **`0` Rust**, **`0` C**, **`0` external deps** |
| **Standard Library & `61` CLI Tools** | `stdlib/`, `tools/` | **100% Pure `PBLang` (`.sapp`)** | None | **`0` Python, `0` Node.js, `0` Rust** |
| **Legacy Rust Workspace** | `crates/` + `Cargo.toml` | Archived reference bootstrap workspace only (not used by active `pblang` binary or releases) | — | Reference only |

---

## 6. `PB-NooGraph v6.5.0`, Stage-4 Total-Sweep + Cross-OS 2nd-Wave Optimizers, and Landmark `PBMathlib 507/507` Prover

### `PB-NooGraph v6.5.0`: Total-Sweep Planner & Certifier, Parallel/SIMD, 5-Axis Dominance, Size Budget, Telemetry, All-10-Backend Router, 8 Silicon Profiles, Cross-OS Governor, 0-B Fusion, 5 Anti-TOCTOU Laws & 6-Class CWE Auditor

Two **0-import leaf modules** (`stdlib:compiler/pb_noograph_core.sapp`, `stdlib:compiler/pb_noograph_security_fabric.sapp`) plus unified CLI (`tools/pbnoograph.sapp`):

| Pillar / Law | Canonical API (`stdlib:compiler/pb_noograph_*.sapp`) | Guarantees & Behavior |
| :--- | :--- | :--- |
| **Total-Sweep Pass Planner (`v6.5.0`)** | `ng_plan_total_sweep_passes(kernel_spec, profile = "x64_avx2_peak")` | Plans callee-saved GPR pinning budgets (`5` x64, `8` ARM64/RISC-V, `4` Wasm32, `2` 16/8-bit/MCU), BMI1/LZCNT bitops (`uses_bitops: true`), Harley-Seal AVX2 CSA popcount (`bytes >= 256` threshold), bounded `[2..128 MiB]` THP, 8-way prefetch for random-access `bsearch`/`bloom`, universal loop inversion across all 8 silicon profiles, and all 6 new `v6.5.0` primitives with `cwe_125_guarded: true`, `monotonic_zero_loss: true`, `frozen: true`, and fail-closed CWE-20/CWE-190 guards |
| **Aggregate Total-Sweep Supremacy Certifier (`v6.5.0`)** | `ng_certify_total_sweep(workloads_arr)` | Certifies aggregate wall/RSS/binary wins and `min`/`avg`/`max` speedup across workload arrays while enforcing `wx_strict: true`, `all_zero_rwx: true`, `rwx_pages: 0`, `anti_toctou_locked: true`, `frozen: true`, and failing closed on `rwx_pages != 0`, NaN/Inf, negative values, non-array, or empty inputs |
| **Work-Stealing Parallel & SIMD Planner (`v6.4.0`)** | `ng_plan_parallel_and_simd(workload_spec, profile = "x64_avx2_peak", cores = 8)` | Plans `atomic_work_steal_lock_xadd` vs `static_blocked` vs `single_thread_eco`, loop-header hoisted `POPCNT`, adaptive `8×/4×/2×/1×` loop unrolling, bounded `[2..64 MiB]` THP (preventing `> 64 MiB` direct-compaction stalls), and all 14 Stage-4 v6.4 composable SIMD primitives across all 8 universal silicon profiles with `cwe_125_guarded: true`, `cwe_362_race_free: true`, `monotonic_zero_loss: true`, `frozen: true`, and fail-closed CWE-20/CWE-190 guards |
| **5-Axis Zero-Loss Dominance Verification Gate (`v6.4.0`)** | `ng_verify_zero_loss_dominance(baseline_metrics, candidate_metrics, competitor_best = nil)` | Simultaneously checks `wall_ms`, `rss_kb`, `minor_faults`, `binary_bytes`, and `energy_mj` for zero regressions (`zero_regressions: true`, `improved_axes`, `regressed_axes`, `unchanged_axes`) + exact advantage ratios vs `competitor_best` (`dominates_all_axes`), enforcing `wx_strict: true`, `rwx_pages: 0`, `anti_toctou_locked: true`, `frozen: true`, and failing closed on non-map/NaN/Inf/negative/missing axes |
| **Binary Size Budget Planner (`v6.3.0`)** | `ng_binary_size_budget_plan(size_spec, profile = "x64_avx2_peak")` | Quantifies compact encoding savings (`movabs` `5 B`, `rbp disp8` `3 B`, `.rodata` string-pool dedup, shared `__pb_s4_mmap_thp` stubs `48 B/stub`) across all 8 universal silicon profiles with `monotonic_zero_bloat: true` (`projected_bytes <= orig_bytes`), ceiling checks, over-savings clamping, `frozen: true`, and fail-closed CWE-20/CWE-190 rejection on non-map/negative/overflow/unknown-profile inputs |
| **Full Multi-Resource Telemetry Auditor (`v6.3.0`)** | `ng_full_resource_telemetry_audit(samples_map)` | Computes exact `min`/`med`/`avg`/`max` across `wall_ms`, `cpu_pct`, `rss_mb`, `minor_faults`, `major_faults`, `ctx_switches`, `energy_watts`, `temp_c`, and `binary_bytes`; derives `energy_mj_est`, `thp_fault_efficiency` (`low_faults`/`moderate`/`high_faults`), `thermal_safe` (`<= 85C`), `zero_major_faults`, `wx_strict: true`, `rwx_pages: 0`, `anti_toctou_locked: true`, `frozen: true`, failing closed on non-map/empty/negative/NaN inputs |
| **Stage-4 SIMD, Unroll & THP Memory Planner (`v6.2.0`)** | `ng_plan_simd_and_memory(loop_spec, profile = "x64_avx2_peak")` | Plans Transparent Huge Pages (`use_thp_hugepages: true` for `>= 2 MiB` on 64-bit `x64_avx2_peak`/`arm64_neon`/`riscv64_rvv`), counted-loop unrolling, and composable Stage-4 SIMD kernels across all 8 silicon profiles with `monotonic_zero_loss: true`, `cwe_125_bounds_guarded: true`, `frozen: true`, and fail-closed CWE-20/CWE-190 rejection |
| **All-10-Backend Matrix Router (`v6.2.0`)** | `ng_backend_matrix_plan(workload_spec, telemetry_snap)` | Ranks ALL **10 `PBLang` execution backends** (`stage4_x64_zero_libc`, `stage3_jit_osr`, `stage3_bytecode_vm`, `c99_transpiler`, `wasm32_wasi`, `arm64_native`, `riscv64_native`, `micro_vm_32bit`, `dos16_com`, `retro8_vm`) anchored to Anti-TOCTOU Law #2 epoch locking with strict `W^X` (`wx_strict: true`, `rwx_pages: 0`, `frozen: true`), failing closed on hostile/corrupt telemetry, workload, OS, or arch |
| **Equality Saturation E-Graph & 8 Universal Silicon Profiles** | `ng_supported_profiles()`, `ng_egraph_new`, `ng_saturate`, `ng_extract_best`, `ng_optimize_expr(expr, profile)` | Saturates `x*3 -> lea3`, `x*8 -> shl`, `a*b+c -> avx2_fma/neon_fma/rvv_fma/wasm_v128_fma`, `rol32`, `magic_div`, `sdiv_pow2` & algebraic identities across **all 8 Universal Silicon Profiles** (`x64_avx2_peak`, `x64_eco_6w`, `arm64_neon`, `riscv64_rvv`, `wasm32_simd`, `dos16_8086`, `retro8_z80_6502`, `mcu_size`) with strict `monotonic_zero_loss == true` (`best_cost <= original_cost`) |
| **Cross-OS Multi-Resource Budget Governor** | `ng_resource_budget_plan(workload, profile, os_target, telemetry_snap)` | Jointly optimizes CPU route/threads, SIMD ISA, runtime tier, RAM budget & zero-allocation fusion, storage compactness (`flash_compact_bytes`/`minimal_elf_kb`/`standard`), energy/power mode (`peak_ac`/`balanced`/`eco_6w`/`ultra_low_power_battery`), and strict `W^X` (`rwx_pages: 0`, `frozen: true`) across **all 8 OS targets** (`linux`, `windows`, `macos`, `android`, `ios`, `wasi`, `bare_metal`, `entelechon_os`), failing closed to `1T_ECO` + `zero_alloc_fusion: true` on thermal/battery/low-RAM or hostile OS/profile/telemetry |
| **6-Class Non-TOCTOU CWE Hardening Auditor** | `ng_audit_cwe_hardening()` | Self-contained adversarial suite certifying `6/6` CWE classes (`CWE-208` Constant-Time IR rejecting `div`/`mod`/`sqrt`/`store_indexed` on `Secret<T>`, `CWE-226` in-place secret zeroization, `CWE-190` byte-span/address overflow rejection, `CWE-20` malformed/hostile OS/profile rejection, `CWE-787` clamping & overlap/over-cap rejection, `CWE-693` strict `W^X` RWX & post-seal tamper rejection) |
| **Zero-Allocation Stream/Loop Deforestation Fusion** | `ng_fuse_pipeline(stages)` | Eliminates intermediate DRAM allocations (`intermediate_alloc_bytes == 0`) for non-escaping stages and emits live-compilable 0-libc Stage-4 `fused_stage4_source` + `unfused_stage4_source` with exact numerical parity |
| **Anti-TOCTOU Law #1: Immutable Snapshot Lease + Spectre Clamp** | `ng_snapshot_slice(hdr, epoch)`, `ng_verify_disjoint_lease(sa, sb, n)`, `ng_clamp_index_spectre_safe(idx, len)` | Freezes slice `ptr`/`len`/`cap` by value so post-snapshot mutations cannot alter leases; rejects `A == B`, partial overlap `B = A + 8`, negative/overflow `n`, and clamps negative/OOB/`len == 0` cleanly |
| **Anti-TOCTOU Law #2: Atomic Epoch-Bound `PB-Fabric`** | `ng_fabric_snapshot_telemetry`, `ng_fabric_plan_epoch`, `ng_fabric_exec_epoch` | Locks `threads`/`isa` immutably per epoch; fails closed to `"1T_ECO"` (`threads: 1`) on thermal `> 90C`, battery `< 15%` unplugged, negative/low RAM, `cores <= 0`, or invalid telemetry; enforces mid-flight epoch invariance |
| **Anti-TOCTOU Law #3: Strict `W^X` Pre-Compiled Dispatch** | `ng_wx_dispatch_init`, `ng_wx_dispatch_select`, `ng_wx_dispatch_mutate_attempt` | Enforces `wx_strict: true, rwx_pages: 0, sealed: true`; rejects RWX descriptors & post-seal mutation/re-bind (`WX_SEALED_IMMUTABLE`) fail-closed |
| **Anti-TOCTOU Law #4: Static `Secret<T>` + Monotonic Sticky Taint** | `ng_secret_wrap`, `ng_public_wrap`, `ng_taint_propagate`, `ng_secret_downgrade_attempt`, `ng_secret_zeroize`, `ng_secret_audit_ir` | Statically rejects secret-dependent branches, secret-indexed lookups, `div`/`mod`/`sqrt`/`store_indexed` & declassification while accepting `cmov_select`/`bit_xor`/`rol32`/`zeroize`; dynamic taint propagates `0 -> 1` only and rejects downgrade (`TAINT_MONOTONIC_NO_DOWNGRADE`) |
| **Anti-TOCTOU Law #5: Monotonic Differential Zero-Loss Gate** | `ng_monotonic_diff_gate`, `ng_audit_all_toctou_laws` | Accepts faster parity-verified candidates, rejects slower candidates (`never_slower: true`), and falls back safely to baseline on any divergence or error |
| **Unified CLI** | `tools/pbnoograph.sapp` | `demo`, `sweep-plan [--profile <8 profiles>]`, `certify-sweep`, `parallel-plan [--profile <8 profiles>] [--cores N]`, `dominance`, `size-audit`, `telemetry`, `simd-plan [--profile <8 profiles>]`, `backends`, `optimize [--profile <8 profiles>]`, `fuse [--n ...]`, `fabric`, `resources [--os <8 OSes>] [--profile ...]`, `audit-toctou`, `audit-cwe`, `proof-carry`, `bench` (all 8 silicon profiles, `--json` & TUI) |

### Universal Cross-OS & Cross-ISA 2nd-Wave Optimizers (`v6.5.0`)

100% Pure-`PBLang` standalone native & WebAssembly emitters (`0/0` check & `--strict-ssot` lint, strict `W^X` `0 RWX` across every OS format):

| Target / OS | Canonical Stdlib Module | `v6.5.0` 2nd-Wave Optimization & Security Highlights |
| :--- | :--- | :--- |
| **Windows PE32+ (`x86_64`)** | `stdlib:native/codegen_pe64.sapp` | In-place `[rbp+disp8]` local ALU mutations, branchless `CMOV`, inverted loops, `IMAGE_DLLCHARACTERISTICS_NX_COMPAT = 1`, `0` RWX sections (`compile_pe64`, `compile_fns`) |
| **Linux ARM64 ELF64 & macOS Apple Silicon Mach-O** | `stdlib:native/codegen_arm64.sapp` | Native `CSEL`, `CBZ`/`CBNZ`, inverted loops alongside `MADD`/`FMADD`/`LSL`/`AND` fusion, `0` RWX segments on both Linux ELF64 (`build_linux_arm64_elf64`) and macOS Mach-O (`build_apple_silicon_macho64`), verified via built-in `emulate_arm64_binary` & `disassemble_arm64` |
| **All 7 Sub-32-Bit & Retro/MCU Targets** | `stdlib:native/codegen_sub32.sapp` | Inverted loops & peephole optimizations across `elf32_x86` (`p_flags=[5]`, `0 RWX`), `pe32_x86` (`NX_COMPAT=1`, `0 RWX`), `elf32_rv32` (`p_flags=[5,6]`, `0 RWX`), plus emulated `dos16_com`, `cpm80_com`, `c64_prg`, and `avr8_hex` |
| **WebAssembly / WASI (`wasm32`)** | `stdlib:codegen_wasm.sapp` | Branchless `select` (`0x1B`), `i64.rotl` (`0x89`), LICM, bottom-tested inverted loops — **`5.27×` vs V8 JS** with compact `\0asm\x01\x00\x00\x00` header & power-of-2 `i64.shl` strength reduction (`compile_wasm`, `compile_wasm_local`) |

### Zero-Copy SIMD `f64buf` (`hpc_gemm`, `f64buf_matvec`, `bitnet_matvec` & Runtime `SHA-NI`)

```pblang
// Contiguous C-backed f64 buffers avoid boxed VM array overhead:
//   - `hpc_gemm` achieves ~41.10 GFLOPS on 512x512 dense FP64 matmul (lazy OpenCL: 0 MB cold GPU RSS on CPU path)
//   - Branchless AVX2+FMA `f64buf_*` & `bitnet_matvec` (mul=0), x64 JIT OP_MOD/OSR, and zero-alloc streaming SHA-NI `sha256`
let a = f64buf_from_array([1.0, 2.0, 3.0, 4.0]);
let b = f64buf_from_array([5.0, 6.0, 7.0, 8.0]);
let c = hpc_gemm(a, b, 2, 2, 2);                   // 2x2 * 2x2 dense GEMM
let y = f64buf_matvec(a, f64buf_from_array([1.0, 1.0]), 2, 2);
```

### Stage-4 `v6.5.0` Total-Sweep x86-64 & 6 New Composable 0-Libc Hardware Primitives (`stdlib:native/codegen_x64.sapp`)

When compiling standalone static zero-libc x86-64 ELF64 binaries via `codegen_x64.compile_fns(...)`, Stage-4 `v6.5.0` adds **Cached BMI1/LZCNT + AVX-512VL/AVX2 Affine BitOps (`[90]` `13 ms`)**, **5/10-GPR Leaf Pinning (`[64]` `19 ms`, including `<main>` callers of `time_ms`/`print` for SipHash-2-4)**, **8-Way Software-Prefetched `s4_i64_bsearch_batch` & Branchless 8-Key-Prefetched `s4_bytes_bloom_probe_batch`**, **32px/iter `s4_bytes_boxblur3x3`**, **128B First-Byte AVX2 `s4_bytes_find_sub`**, **AVX-512VL 128B / Harley-Seal 256B CSA `s4_bytes_popcnt`**, and **6 new composable 0-libc hardware primitives** (`ELF_MIN 199 B/364 B/367 B`, Stage-4 Pure Runtime `131,459 B`, `0` `RWE` strict `W^X`, `6.5.0-stage4-pure`) alongside all `v6.0–v6.4` passes and intrinsics:

| Intrinsic / Optimization | Hardware / Syscall Operation | Description |
| :--- | :--- | :--- |
| Cached BMI1/LZCNT + AVX-512VL/AVX2 Affine BitOps (`v6.5.0`) | Cached `tzcnt`/`lzcnt` + Hybrid AVX-512VL/AVX2 vectorized affine bitops (`[90]` `13 ms`) | Vectorizes affine `popcnt`/`ctz`/`clz` loops with exact `0..64` parity on `x == 0`, `1`, `-1` & arbitrary counts |
| 5/10-GPR Leaf Pinning (`v6.5.0`) | Callee-saved 5/10-GPR pinning incl. `<main>` (`[64]` `19 ms`) | Eliminates stack spills in hot `<main>` & leaf ARX/SipHash-2-4 loops calling `time_ms`/`print` |
| 8-Way Prefetch `bsearch_batch` & `bloom_probe_batch` (`v6.5.0`) | `prefetcht0` 8-way pipelined lookups + branchless byte loads | Hides DRAM latency on large batched binary search and 2-hash 64-bit Bloom filter probes |
| 32px `boxblur3x3`, 128B `find_sub` & AVX-512VL/Harley-Seal `bytes_popcnt` (`v6.5.0`) | 32px/iter AVX2 blur, 128B first-byte AVX2 filter, AVX-512VL 128B + Harley-Seal 256B CSA | High-throughput image, substring, and bit-population kernels with zero CWE-125 over-read |
| `s4_i64_fill_mod_affine(dst, n, step, init, mod, bias)` (`v6.5.0`) | 8-wide AVX2 + scalar tail + 63-bit huge-mod branchless unsigned fallback | 0-libc `dst[i] = ((i * step + init) % mod) + bias` returning `dst`; fail-closed on NULL/`n<=0`/`mod<=0`/neg `step`/`init` |
| `s4_f64_mandelbrot_row(x0, dx, ci, width, max_iter)` (`v6.5.0`) | 4-wide AVX2+FMA + SSE2 escape-time accumulator | 0-libc Mandelbrot row iteration sum with exact `1T` & `8T` work-steal `s4_parallel_for` parity; fail-closed on `width<=0`/`max_iter<=0` -> `0` |
| `s4_bytes_base64_enc(src, n, dst)` (`v6.5.0`) | 256-bit AVX2 RFC-4648 Base64 encoder | 0-libc `"f"->"Zg=="`, `"fo"->"Zm8="`, `"foo"->"Zm9v"`, `"foobar"->"Zm9vYmFy"`; fail-closed on NULL/`n<0`/overlap -> `-1` |
| `s4_f64_gelu_vec(x, y, n)` (`v6.5.0`) | 4-wide AVX2+FMA tanh-approximation GELU + SSE2 | 0-libc returns `y`, in-place `x == y` safe, extreme `±100` overflow-safe; fail-closed on NULL/`n<=0`/partial-overlap -> `0` |
| `s4_i64_merge_sorted(a, na, b, nb, out)` (`v6.5.0`) | Branchless `CMOV` + `LEA` sorted merge | 0-libc merges sorted `a[0..na)` and `b[0..nb)` into `out` returning `na + nb`; fail-closed on NULL/neg/overlap -> `-1` |
| `s4_f64_cosine_sim(a, b, n)` (`v6.5.0`) | Fused single-pass 8-wide/4-wide AVX2+FMA + overflow-safe `sqrt(na)*sqrt(nb)` | 0-libc cosine similarity (`1.0` collinear, `-1.0` antiparallel, `0.0` orthogonal); fail-closed on zero-norm/NULL/`n<=0` -> `0.0` |
| Loop-Header Hoisted `POPCNT` & False-Dep Breaker (`v6.4.0`) | Hoisted CPUID check + `xor r, r; popcnt` | Eliminates per-iteration CPUID branches and Intel/AMD `popcnt` false destination dependencies |
| Induction-Variable `4×` & Compact `8×` Loop Unrolling (`v6.4.0`) | Mode-2 `4×` induction-var & `8×` countdown peel+unroll | Unrolls both pure countdown (`<= 8` stmts `8×`) and induction-variable loops with exact post-loop `i == N` parity across `-3..1001` |
| 64-bit `rol64` (`bit_shr_u`) & 11-Reg XMM / VEX 3-Addr (`v6.4.0`) | Unsigned `shr` + `rol r64, imm8` + VEX `vaddsd`/`vmulsd` | Native unsigned 64-bit right shift (`bit_shr_u(-2, 1) > 0`), 1-insn 64-bit rotate, and 11-reg XMM leaf pinning |
| Atomic `lock xadd` Work-Stealing `s4_parallel_for` (`v6.4.0`) | Lock-free `lock xadd` dynamic chunk stealing + `clone`/`futex` | Exact `1T`/`4T`/`8T` parity on irregular workloads (Mandelbrot/raytracing/CSR) with CWE-362 race-free barrier |
| `s4_f64_quad_rational_sum(a, b, n, num_c, den_a, den_b)` (`v6.4.0`) | 256-bit AVX2+FMA midpoint rational quadrature | 0-libc $\int_a^b \frac{c}{a_0 + b_0 x^2}\,dx$ (e.g., $\pi$ to 9 digits in `100k` panels); fail-closed on `n <= 0` -> `0` |
| `s4_i64_minmax_sum(arr, n, out3)` (`v6.4.0`) | Fused single-pass 256-bit AVX2 `min`/`max`/`sum` | 0-libc writes `[min, max, sum]` into `out3` and returns `out3`; fail-closed on NULL/`n <= 0` -> `0` |
| `s4_i64_filter_gt_count(arr, n, thresh)` (`v6.4.0`) | 256-bit AVX2 `vpcmpgtq` branchless count | 0-libc counts `arr[i] > thresh`; fail-closed on NULL/`n <= 0` -> `0` |
| `s4_bytes_popcnt(buf, n)` (`v6.5.0` AVX-512VL / Harley-Seal CSA) | AVX-512VL 128B + Harley-Seal 256B CSA + 64B Mula + tail | 0-libc total set bits across `n`-byte buffer; fail-closed on NULL/`n <= 0` -> `0` |
| `s4_bytes_boxblur3x3(src, dst, rows, cols)` (`v6.5.0` 32px AVX2) | 32px/16px AVX2 `3×3` interior box-blur (`sum / 9`) | 0-libc returns `dst`; fail-closed on NULL/`src == dst` alias/`rows < 3`/`cols < 3` -> `0` |
| `s4_f64_softmax_rows(src, dst, rows, cols)` (`v6.4.0`) | Fused max-shifted overflow-free 256-bit AVX2+FMA softmax | 0-libc row-wise softmax (sum `= 1.0`, in-place `src == dst` safe); fail-closed on NULL/`rows <= 0`/`cols <= 0` -> `0` |
| `s4_i64_bfs_csr(row_ptr, col_idx, queue, n, start)` (`v6.4.0`) | 0-libc CSR Breadth-First Search with bitmap visited set | Returns reachable node count from `start`; fail-closed on NULL/`n <= 0`/OOB `start` -> `0` |
| `s4_bytes_levenshtein(s1, n1, s2, n2)` (`v6.4.0`) | Myers 64-bit bit-parallel DP (single-word `<= 64` & multi-word `> 64`) | Exact Levenshtein edit distance; fail-closed on NULL/`n1 < 0`/`n2 < 0` -> `-1` |
| `s4_i64_dijkstra_dense(adj, dist, n, src)` (`v6.4.0`) | 0-libc dense-graph Dijkstra shortest paths | Returns `dist` with shortest distances from `src`; fail-closed on NULL/`n <= 0`/OOB `src` -> `0` |
| `s4_i64_bsearch_batch(sorted, n, queries, out, qn)` (`v6.5.0` 8-way prefetch) | 8-way software-prefetched branchless `CMOV` batched binary search | Writes match index (or `-1`) to `out` and returns total hit count; fail-closed on NULL/`n <= 0`/`qn <= 0` -> `0` |
| `s4_bytes_bloom_probe_batch(bits, mask, keys, n)` (`v6.5.0` 8-key prefetch) | Branchless 8-key software-prefetched 2-hash 64-bit Bloom probe | Returns number of keys hitting both hash bits; fail-closed on NULL/`n <= 0` -> `0` |
| `s4_f64_nbody_step(state_7n, n, dt)` (`v6.4.0`) | 256-bit AVX2+FMA SoA N-Body gravitational step | Updates velocities & positions in-place (`0` on success); fail-closed on NULL/`n <= 0` -> `-1` |
| Compact x86-64 Encoding & Shared THP Stub (`v6.3.0`) | `mov r32, imm32`, `[rbp-disp8]`, `.rodata` string pool + `__pb_s4_mmap_thp` / `__pb_s4_mmap_thp_q` | Keeps `ELF_MIN` at `199 B/364 B/367 B` and `sovereign_pure_runtime` at `131,459 B` with `0` `RWE` segments strict `W^X` |
| Inline Hardware BitOps (`v6.3.0`) | Inline `bsf`+`cmovz` (`s4_i64_ctz`), `bsr`+`xor 63`+`cmovz` (`s4_i64_clz`), hoisted inline `popcnt` (`s4_i64_popcnt`) | Eliminates call overhead on hot bit-manipulation paths (`0..64` exact parity across edge cases & 100k sweep; automatic SWAR fallback on non-POPCNT CPUs) |
| Direct XMM Binary Ops (`v6.3.0`) | Direct XMM register-to-register `addsd`/`subsd`/`mulsd`/`divsd` | Eliminates redundant GPR↔XMM round-trips in scalar FP64 hot loops (Lorenz / Simpson / Kalman exact parity) |
| `s4_f64_fill_mod_affine(dst, n, mod, scale_f64, offset_f64)` (`v6.3.0`) | Division-free 8-wide AVX2+FMA + periodic fast path (`mod in {1,2,4}`) + SSE2 fallback | 0-libc `dst[i] = f64(i % mod) * scale + offset` returning `dst`; fail-closed on NULL/`n <= 0`/`n >= 2^59`/`mod <= 0` (`CWE-190`/`369`) |
| `s4_f64_spmv_csr(vals, col_idx, row_ptr, x, y, nrows)` (`v6.4.0` 4-acc pipelined) | 4-accumulator pipelined FMA gather (`vfmadd231sd`) + `prefetcht0` + SSE2 fallback | 0-libc CSR Sparse Matrix-Vector Multiply returning `y` (incl. empty rows); fail-closed on NULL/`nrows <= 0`/`nrows >= 2^59`/negative or reversed `row_ptr` (`CWE-125`/`190`) |
| `s4_bytes_find_sub(hay, hay_len, pat, pat_len)` (`v6.5.0` 128B first-byte AVX2) | 128B first-byte AVX2 fast filter + lazy last-byte + 1-byte tail-jump to `find_u8` + 8B/1B verify | 0-libc first-match substring index (or `-1`) with zero CWE-125 over-read; fail-closed on NULL/`hay_len <= 0`/`pat_len <= 0`/`pat_len > hay_len` |
| Transparent Huge Pages `MADV_HUGEPAGE` (`v6.2.0`) | `SYS_madvise(addr, len, 14)` on `mmap >= 2 MiB` (`0` `RWE` strict `W^X`) | Cuts TLB misses on large `>= 2 MiB` native buffers while maintaining strict `W^X` (`0` `RWE` ELF segments) |
| `s4_bytes_count_transitions(ptr, n)` (`v6.2.0`) | 2× unrolled 64 B/iter AVX2 (`vmovdqu`/`vpcmpeqb`/`vpmovmskb`/`not`/`popcnt`) + tail | 0-libc count of `i in [0..n-2]` where `ptr[i] != ptr[i+1]`; zero CWE-125 over-read; fail-closed NULL/`n <= 1 -> 0` |
| `s4_bytes_hamming_u8(a_ptr, b_ptr, n)` (`v6.2.0`) | Single-pass 2× unrolled 64 B/iter AVX2 (0 intermediate XOR writes) + tail | 0-libc count of `i in [0..n-1]` where `a[i] != b[i]`; identical -> `0`; fail-closed NULL/`n <= 0 -> 0` |
| `s4_f64_rot2_strided(state_ptr, total_n, step, cos_f64, sin_f64)` (`v6.2.0`) | `step==1` SSE2, `step==2` 128b `movupd`, `step>=4` 256b AVX2+FMA (`cos`/`sin` broadcast once) | 0-libc full strided quantum/Givens layer across all `2*step` blocks in one call (unitary norm `< 1e-9`); fail-closed NULL/`step <= 0`/`2*step > total_n` |
| `s4_i64_floyd_allpairs(mat_ptr, n)` (`v6.3.0` 8-wide) | 8-wide batched 256b AVX2 + negative-diagonal guard + `cmovl` fallback | 0-libc full tropical min-plus Floyd-Warshall all-pairs shortest paths (`N = 1, 4, 7, 17, 64`); fail-closed NULL/`n <= 0`/`n > 16384` |
| `s4_f64_map_fma(dst, a, b, c, n)` (`v6.2.0`) | 2× unrolled 8-double/iter 256b AVX2+FMA `dst[i] = a[i]*b[i] + c[i]` + SSE2 | 0-libc vectorized ternary FMA; exact alias `dst == a/b/c` safe; fail-closed NULL/`n <= 0`/partial-overlap |
| `s4_f64_quad_hits(dx, dy, n, cx, nspheres, z0_f64, r2_f64)` (`v6.2.0`) | 4-ray-parallel 256b AVX2+FMA (`vfmadd231pd`/`vfmsub231pd`/`vcmplepd`/`vpsubq`) + SSE2 | 0-libc quadratic ray-sphere intersection hit counter (`b^2 - a*c >= 0.0`); fail-closed NULL/`n <= 0`/`nspheres <= 0` |
| `s4_f64_cnd_vec(x_ptr, out_ptr, n)` (`v6.2.0`) | 4-wide 256b AVX2 branchless CND (`vcmpltpd`/`vblendvpd`) + SSE2 fallback | 0-libc vectorized cumulative normal distribution (`tol < 1e-9`); in-place `x == out` safe; fail-closed NULL/`n <= 0`/partial-overlap |
| Process-Wide Once-Cached CPUID/XGETBV (`v6.1.0`) | Strict `W^X` (`0` `RWE` ELF segments) cached `__pb_has_avx2_fma` & `__pb_has_sse42` | Probes `cpuid`/`xgetbv` once per process in RW data cache (zero RWX pages), eliminating repeated CPUID overhead across 10k+ AVX2/SSE4.2 kernel calls |
| 1-Insn In-Place GPR/ARX & Direct XMM Accumulate (`v6.1.0`) | Direct `add`/`sub`/`xor`/`rol` GPR & `addsd`/`subsd`/`mulsd`/`divsd` XMM | Emits 1-instruction in-place ARX/GPR updates (ChaCha20, SipHash-style ARX, deforestation) and in-place XMM accumulators (`acc = f64_add/sub/mul/div(acc, rhs)`) |
| Branchless FP64 Conditional Select (`v6.1.0`) | `ucomisd` + branchless XMM mask/blend selection | Lowers `if f64_lt(x, 0.0) { r = ...; } else { r = ...; }` branchlessly with exact negative, zero, positive, and NaN parity |
| `s4_bytes_find_u8(ptr, n, byte_val)` (`v6.1.0` 128 B/iter 4× AVX2) | 4× unrolled 256-bit AVX2 (`vpbroadcastb`/`vpcmpeqb`/`vpor`/`vpmovmskb`/`bsf`) + tail | 128 B/iter 0-libc first-match byte search returning exact index or `-1` across boundaries `0..4097` + NULL/`n <= 0` fail-closed |
| `s4_i64_min_add_row(dst, src, bias, n)` (`v6.1.0`) | 2× unrolled 8× `i64`/iter AVX2 (`vpbroadcastq`/`vpaddq`/`vpcmpgtq`/`vpblendvb`) + `cmovl` | 0-libc `dst[j] = min(dst[j], src[j] + bias)` for shortest paths/Floyd-Warshall/DP; `dst == src` safe, NULL/`n <= 0`/partial-overlap fail-closed |
| `s4_f64_rot2(a, b, cos_f64, sin_f64, n)` (`v6.1.0`) | 2× unrolled 8-double/iter AVX2+FMA (`vfmsub231pd`/`vfmadd231pd`) + SSE2 | 0-libc in-place Givens / Quantum 2×2 rotation `na = c*a - s*b`, `nb = s*a + c*b` (unitary norm conserved); fail-closed on `a == b` & partial overlap (CWE-787) |
| `s4_f64_fir_conv(sig, coef, out, n, taps)` (`v6.1.0`) | 4× unrolled 16-outputs/iter AVX2+FMA + SSE2 fallback | 0-libc 1D FIR/convolution `out[i] = sum_{k=0..taps-1} sig[i+k]*coef[k]`; fail-closed on NULL/`n <= 0`/`taps <= 0`/overlap (CWE-787/190) |
| `s4_bytes_adler32(ptr, n)` (`v6.1.0`) | Chunked (`NMAX=5536`) AVX2 (`vpsadbw`/`vpmaddubsw`/`vpmaddwd`) + scalar tail | 0-libc exact RFC 1950 unsigned 32-bit Adler-32 (`"" == 1`, `"Wikipedia" == 300286872`, `"123456789" == 152961502`, NULL/`n <= 0` -> `1`) |
| Multi-Statement Leaf Auto-Inliner & Local Constant Propagation (`v6.0.0`) | Call-site multi-stmt AST expansion + constant forwarding | Inlines multi-statement pure leaf helpers (`fast_exp`, `cnd` Black-Scholes) and propagates local integer/bitmask constants (`let mask = 4294967295;`) into hardware `rol`/mask-elision |
| Compile-Time FP64 Constant Folding & LICM (`v6.0.0`) | Exact IEEE-754 binary64 folding + loop-invariant hoisting | Evaluates pure `f64_*` constant trees at compile time and hoists loop-invariant FP64 constants out of hot loops |
| `s4_bytes_sobel3x3(img_ptr, rows, cols)` (`v6.0.0`) | 256-bit AVX2 16-pixel/iter `vpmovzxbw`/`vpabsw`/`vpmaddwd` + scalar fallback | 0-libc Sobel `3×3` interior edge-magnitude sum `sum(|gx|+|gy|)` (`5×5`, `17×19` unaligned, `256×256` exact parity) |
| `s4_f64_layernorm_relu(x, y, rows, cols, eps_f64)` (`v6.0.0`) | Fused 256-bit AVX2+FMA per-row LayerNorm + ReLU + SSE2 fallback | 0-libc `max(0, (x - mean) / sqrt(var + eps))` per row (`1×7`, `5×13`, `64×64` exact parity) |
| `s4_i64_groupby_sum(keys, vals, sums, n, num_groups)` (`v6.0.0`) | Anti-TOCTOU register capture + unsigned OOB check + 4× unrolled scatter-add | 0-libc group-by sum safely ignoring adversarial OOB keys (`< 0` or `>= num_groups`) |
| `s4_i64_radix_sort32(arr, tmp, n)` (`v6.0.0`) | Single-scan fused 4-histogram + 4-pass LSD Base-256 radix sort (8 KiB stack) | 0-libc `O(n)` stable radix sort over non-negative 32-bit `i64` keys (`0, 1, 7, 1000, 50000`) |
| Universal Granlund-Montgomery Magic `/` & `%` | `imul` high-half + `sar` + sign-correction (no `idiv`) | Replaces signed constant division & modulo for arbitrary divisors (`3, 5, 7, 10, 13, 17, 26, 97, 997, 1000000`, incl. negatives & 50-bit ints; respects `set_overflow_check(true)`) |
| Hardware 32-bit `rol`/`ror` & Mask Elision | `rol r32, imm8` / `ror r32, imm8` / 32-bit `add` | Lowers 32-bit rotate idioms and modular 32-bit adds directly to hardware instructions (RFC 8439 ChaCha20 1-round, 20-round & 100k quarter-rounds) |
| SIB `disp8` Folding & Branchless `min3`/`max3` `CMOV` | `[base + idx*scale + disp8]` + chained `cmp`/`cmovcc` | Folds constant offsets into SIB addressing and lowers 3-way min/max to branchless `cmov` chains (Levenshtein `200×200`, Dijkstra `V=100`) |
| `s4_bytes_fill(dst, n, val_u8)` | 256-bit AVX2 `vpbroadcastb` 64B/iter + ERMS `rep stosb` | 0-libc byte buffer fill with exact unaligned scalar tail (`[0, 1, 31, 32, 65, 4099]`) |
| `s4_bytes_fill_linear(dst, n, mul_u8, add_u8)` | 256-bit AVX2 `vpaddb` 64B/iter + scalar tail | 0-libc linear byte pattern fill `dst[i] = (i * mul_u8 + add_u8) & 255` |
| `s4_bytes_fill_lut4(dst, n, packed4_u32)` | 256-bit AVX2 `vpbroadcastd` 64B/iter + 4B/1B tail | 0-libc repeating 4-byte pattern fill (little-endian `packed4_u32`) |
| `s4_bytes_crc32_ieee(ptr, n)` | Slice-by-8 with cached 8 KiB `mmap` table (0-libc) | Exact unsigned IEEE 802.3 CRC-32 (`0xEDB88320`, `"123456789"` == `3421780262` = `0xCBF43926`) |
| `s4_bytes_crc32c(ptr, n)` | Cached-CPUID SSE4.2 4×-unrolled `crc32` + scalar fallback | Exact unsigned Castagnoli CRC-32C (`0x82F63B78`, `"123456789"` == `3808858755` = `0xE3069283`) |
| `s4_f64_stencil5(dst, src, rows, cols, weight_f64)` | 8-wide 256-bit AVX2 `vaddpd`/`vmulpd` + 4-wide/scalar tail & SSE2 | 0-libc 5-point 2D Jacobi/Laplace stencil `dst[r,c] = (up+down+left+right)*weight_f64` (`17×19`, `64×64×10`) |
| `s4_f64_fft_stage(re, im, n, flen, wlen_r, wlen_i)` | 4-wide 256-bit AVX2+FMA radix-2 butterfly + SSE2 fallback | 0-libc in-place Cooley-Tukey radix-2 FFT stage (`N=64`, `N=1024`) |
| `s4_nproc()` | Linux `SYS_sched_getaffinity` (`204`, 0-libc) | Returns online CPU hardware thread count clamped to `[1..64]` |
| `s4_parallel_gemm(A, B, C, m, k, n, nthreads)` | `SYS_mmap` + `SYS_clone` + `SYS_futex` + `SYS_munmap` + 4×8 AVX2+FMA | 0-libc multi-core dense FP64 GEMM across `1..nthreads` Linux OS threads with zero stack leak |
| `s4_parallel_for(start, end, threads, fn_ptr, ctx_ptr)` | `SYS_clone` + `SYS_futex` worker dispatch (0-libc) | Calls `fn_ptr(chunk_start, chunk_end, ctx_ptr, thread_id)` across parallel OS threads |
| Branchless `CMOV` Lowering & 64-bit Constant Hoisting | `cmp` + `cmovcc`, pre-header `movabs` | Lowers conditional assignments branchlessly (Binary Search 10k) and hoists large 64-bit immediates out of hot inner loops (FNV-1a) |
| Frame-Pointer-Free Recursive Prologues | Minimal `sub rsp` / `add rsp` + register args | Eliminates redundant `rbp` frame-pointer traffic in recursive calls (`ack(3,6)==509`, `tak(18,12,6)==7`, `fib(28)==317811`) |
| `s4_f64_transpose(dst, src, rows, cols)` | 32×32 blocked 256-bit AVX2 4×4 transpose + scalar tail | 0-libc AVX2 matrix transpose with exact parity on unaligned `13×17`, `33×65`, and `128×128` matrices |
| `s4_f64_matvec(a, x, y, rows, cols)` | 4-row-unrolled 256-bit `vmovupd` + `vfmadd231pd` + tail | 0-libc AVX2+FMA matrix-vector multiply `y = A * x` (exact parity on unaligned `13×17` & `128×128`) |
| `s4_bytes_count(buf, n, byte_val)` | 2× unrolled 256-bit `vpbroadcastb` + `vpcmpeqb` + `vpmovmskb` + `popcnt` | 0-libc AVX2 byte-occurrence counter across any length `[0, 1, 31, 32, 33, 1027]` (e.g., DNA GC-count) |
| `s4_bytes_xor(dst, src, n)` | 2× unrolled 256-bit `vmovdqu` + `vpxor` + tail | 0-libc AVX2 in-place vectorized byte XOR (`dst ^= src`; round-trip parity on any unaligned length) |
| `s4_i64_popcnt(x)` / `s4_i64_ctz(x)` / `s4_i64_clz(x)` | Cached inline `popcnt` (+ SWAR) / inline `bsf`+`cmovz` / inline `bsr`+`cmovz` | Direct 64-bit bit-count and trailing/leading zero-bit intrinsics (`0..64`, exact edge cases `0, 1, 2, -1, 0x5555...5555, 1<<62, 1<<63` + 100k sweep & N-Queens `N=10` `724`) |
| `s4_f64_dot(a, b, n)` | 256-bit `vmovupd` + `vfmadd231pd` + tail | 0-libc 256-bit AVX2+FMA dot product over `s4_f64_*` buffers (exact parity on any unaligned `n` & `100,000+` vectors) |
| `s4_f64_sum(a, n)` | 256-bit `vaddpd` + horizontal reduce + tail | 0-libc 256-bit AVX2 horizontal reduction sum of an `s4_f64_*` buffer |
| `s4_f64_axpy(y, x, alpha, n)` | 256-bit `vbroadcastsd` + `vfmadd231pd` + `vmovupd` | 0-libc 256-bit AVX2+FMA in-place `y[i] += alpha * x[i]` with exact unaligned scalar tail |
| `s4_f64_gemm(a, b, c, m, k, n)` | 256-bit AVX2+FMA 2-row×8-double micro-kernel + SSE2 fallback | 0-libc dense matrix multiply `C[m×n] = A[m×k] * B[k×n]` (exact parity on unaligned `13×17×11` & `64×64×64`) |
| 8–9 GPR Allocator, Branchless Predication & TCO | `rbx/r12..r15/rsi/rdi/r8..r11`, `setcc`/`adc`, tail `jmp` | Eliminates inner-loop spills (Prime Sieve `100k`, N-Body, Quicksort), branch mispredicts (Monte Carlo), and stack overflow on deep tail recursion (`sum_tail(100000, 0)`) |
| `f64_from_i64(n)` / `f64_to_i64(x)` | `cvtsi2sd` / `cvttsd2si` | Convert signed `i64` ↔ IEEE-754 `f64` (direct XMM / leaf `xmm8..xmm15` pinned path) |
| `f64_add/sub/mul/div(a, b)` | `addsd` / `subsd` / `mulsd` / `divsd` | Hardware double-precision arithmetic fused directly in XMM registers |
| `f64_sqrt(a)` / `f64_fma(a, b, c)` | `sqrtsd` / `mulsd` + `addsd` | Hardware square root and fused multiply-add (`a * b + c`) |
| `f64_neg(a)` / `f64_abs(a)` | Sign-bit `xor` / `and` | Branchless IEEE-754 negation and absolute value |
| `f64_lt/le/eq/gt/ge(a, b)` | `ucomisd` (NaN-safe, direct branch) | Ordered IEEE-754 comparisons returning `1` or `0` (`NaN` always returns `0`; direct `if f64_gt/ge` fusion) |
| `f64_min(a, b)` / `f64_max(a, b)` | `minsd` / `maxsd` | Hardware IEEE-754 minimum and maximum in XMM registers |
| `s4_bytes_alloc(n)` / `s4_bytes_get(buf, i)` / `s4_bytes_set(buf, i, v)` | Shared `__pb_s4_mmap_thp` (+ THP `>= 2 MiB`) + `movzx`/`mov` byte | 0-libc native byte arrays (e.g., Sieve of Eratosthenes `100,000` → `9592` primes, zero `libc`) |
| `s4_i64_alloc(n)` / `s4_i64_get(buf, i)` / `s4_i64_set(buf, i, v)` | Shared `__pb_s4_mmap_thp_q` (+ THP `>= 2 MiB`) + scaled `[reg + idx*8]` | 0-libc native `i64` arrays (e.g., native Quicksort `10,000` ints + binary search, zero `libc`) |
| `s4_f64_alloc(n)` / `s4_f64_get(buf, i)` / `s4_f64_set(buf, i, v)` | Shared `__pb_s4_mmap_thp_q` (+ THP `>= 2 MiB`) + direct `movsd` XMM load/store | 0-libc native `f64` arrays (N-Body, Mandelbrot & 256-bit AVX2+FMA vector kernels, zero `libc`) |

### Landmark `PBMathlib 507/507` Lean-4.36-Class Automated Theorem Prover & Proof-Carrying IR (`stdlib:math/sovereign_lean_auto_tactics.sapp` & `tools/pbprove.sapp`)

Zero-import automated decision procedures and compiler proof-carrying certificate engine (`0` external imports, `0` C LOC, **`507` combined CIC + auto-proved theorems with `0 sorry`**):

| Export / CLI | Lean-4.36 Equivalent | Capabilities |
| :--- | :--- | :--- |
| `tac_verify_base64_len` (`v6.5.0`) | Compiler PCC (`CWE-787` Base64) | Formal `tac_omega` RFC-4648 exact output buffer length (`out_len = 4 * ceil(n / 3)`) & buffer-overflow freedom certificate (`cwe_787_free: true`, concrete & symbolic `3*k -> 4*k`); fails closed on off-by-1 capacity or negative `n`/`cap` |
| `tac_verify_cosine_cauchy` (`v6.5.0`) | Compiler PCC (`Cauchy-Schwarz`) | Formal Cauchy-Schwarz unit-interval certificate (`dot^2 <= na * nb`, `unit_interval_safe: true`) via exact integer/rational `tac_omega` AND 2D/3D symbolic SOS `tac_nlinarith`; fails closed on `dot_sq > na * nb` or negative norms |
| `tac_verify_harley_seal_popcnt` (`v6.5.0`) | Compiler PCC (`CWE-125` Harley-Seal) | Formal `tac_omega` AVX2 Harley-Seal 256-byte CSA block+tail partition (`256 * blocks_256 + rem_bytes = n`) & bit-count bound (`0 <= bits <= 8 * n`, `cwe_125_free: true`); fails closed on `bits > 8 * n` or negative inputs |
| `tac_verify_myers_dp` (`v6.4.0`) | Compiler PCC (`CWE-125` Myers DP) | Formal `tac_omega` Myers 64-bit bit-parallel Levenshtein DP metric & word-coverage certificate proving `len1 >= 0`, `len2 >= 0`, `dist >= 0`, `|len1 - len2| <= dist <= max(len1, len2)`, and `64 * words >= len1` (`metric_valid: true`, `cwe_125_free: true`); fails closed on invalid triangle/negative bounds |
| `tac_verify_worksteal_partition` (`v6.4.0`) | Compiler PCC (`CWE-362` Work-Steal) | Formal `tac_omega` lock-free `lock xadd` work-stealing disjoint partition certificate proving `total_items >= 0`, `1 <= chunk_size <= 65536`, `1 <= nthreads <= 256`, `chunk_size * num_chunks >= total_items`, tight ceiling, and disjoint intervals (`disjoint_cover: true`, `cwe_362_safe: true`); fails closed on `chunk=0`/`nthreads=512`/negative |
| `tac_verify_softmax_simplex` (`v6.4.0`) | Compiler PCC (AVX2 Softmax) | Formal `tac_omega` + `tac_positivity` fused AVX2 softmax max-shift stability certificate proving `n >= 1`, `max_shift_le_zero == true`, `n > 0`, and `Z = 1 + rest_exp > 0` (`overflow_free: true`, `shift_stable: true`, `simplex_valid: true`); fails closed on `n <= 0` or `max_shift_le_zero = false` |
| `tac_verify_size_monotonic` (`v6.3.0`) | Compiler PCC (Size) | Formal `tac_omega` binary size monotonicity & flash/RAM ceiling certificate proving `0 <= opt_bytes`, `opt_bytes <= orig_bytes` (`zero_bloat`), and `opt_bytes <= budget_bytes` (`within_budget`) under consistent hypotheses; fails closed on bloat, over-budget, negative sizes, or inconsistent hyps |
| `tac_verify_bitop_bounds` (`v6.3.0`) | Compiler PCC (BitOps) | Formal `tac_omega` hardware BitOps bounds certificate (`op_name in ["popcnt","ctz","clz"]`, `bit_width in [8,16,32,64]`) proving `0 <= result_var <= bit_width` (`bounds_safe: true`); fails closed on invalid op/width or out-of-range values |
| `tac_verify_csr_bounds` (`v6.3.0`) | Compiler PCC (`CWE-125`) | Formal `tac_omega` CSR SpMV memory safety certificate proving `0 <= row_start <= row_end <= nnz` and `0 <= col < ncols` (`cwe_125_free: true`, `csr_memory_safe: true`); fails closed on reversed row pointers, `row_end > nnz`, or `col >= ncols` |
| `tac_verify_unroll_equiv` (`v6.2.0`) | Compiler PCC (Unroll) | Formal `tac_omega` Euclidean loop-unroll equivalence certificate (`2 <= factor <= 16`, CWE-20 validated) proving `n >= 0`, `q >= 0`, `0 <= r <= f-1`, `f*q <= n`, and consistent `f*q + r = n`; fails closed on `factor=1` or negative `n` |
| `tac_verify_simd_lane_bounds` (`v6.2.0`) | Compiler PCC (`CWE-125`) | Formal `tac_omega` SIMD vector load lane bounds certificate (`1 <= lane_width <= 64`) proving `idx >= 0` & `idx + lane_width <= cap` (`cwe_125_free: true`); fails closed on tail over-read (`CWE-125`) |
| `tac_abbrev_ring` (`v6.2.0`) | `let`/`abbrev` + `ring` | Token-safe identifier-boundary algebraic abbreviation expansion (CWE-400 capped `<= 16` defs & `<= 8192` chars, cycle-guarded) backed by `tac_ring` (e.g., Newton symmetric identities); fails closed on false identities |
| `tac_polyrith` (`v6.1.0`) | `polyrith` | Automated polynomial ideal-membership witness discovery over linear & quadratic hypotheses, independently verified via `tac_linear_combination`/`tac_ring` and failing closed on unprovable goals |
| `tac_decide_range` (`v6.1.0`) | `decide` (bounded range) | Exact `bigint` bounded `forall`/`exists` range decider (`+ - * / % ^`, `gcd`, `lcm`, `fact`, `is_prime`, `mod_pow`) returning concrete witnesses or counterexamples (e.g., `n=40`) with strict CWE-400 span cap (`<= 10000`) |
| `tac_verify_cost_monotonic` (`v6.1.0`) | Compiler PCC (`PB-NooGraph`) | Formal `tac_omega` zero-loss cost certificate proving BOTH `opt_cost >= 0` AND `opt_cost <= orig_cost` for concrete (`85 -> 23`) and symbolic (`c_new <= c_old`) schedules, failing closed on regressions or negative costs |
| `tac_push_neg` (`v6.0.0`) | `push_neg` | Certified negation pushing across De Morgan connectives, prenex quantifiers & arithmetic comparisons (`<`, `<=`, `>`, `>=`, `=`, `!=`), independently verified by `tac_tauto` + `tac_linarith` order dichotomy |
| `tac_linear_combination` (`v6.0.0`) | `linear_combination` | Verifies explicit polynomial ideal-membership witnesses `lhs_goal - rhs_goal = sum_i w_i * (lhs_i - rhs_i)` via `tac_ring`, failing closed on bad weights |
| `tac_proof_carry_ir` (`v6.0.0`) | Compiler PCC (`PB-NooGraph`) | Certifies `bounds` (`0 <= i < cap` -> `safe_to_elide_bounds_check`), `disjoint` (`start_a + len_a <= start_b` or symmetric -> `safe_to_vectorize_disjoint`), and `rewrite` (`old_expr = new_expr` -> `rewrite_sound`), failing closed on unsafe overlaps or unsound rewrites |
| `tac_positivity` | `positivity` | Structural sign inference (`strict_pos` `x^2+1`, `nonneg` `a^2+b^2`, hyps `x>0, y>=0 |- x+y>0`) + exact SOS fallback (`2*x^2-2*x*y+y^2`), failing closed on sign-indefinite `x - y` |
| `tac_gcongr` | `gcongr` | Generalized monotonicity congruence over sums, differences, scaled/nonnegative products, strict inequalities & powers (`a<=b, c<=d |- a+c <= b+d`), failing closed on reversed inequalities |
| `tac_aesop_lite` | `aesop` | Prioritized multi-stage Lean 4 proof search (`simp -> exfalso -> tauto -> norm_num -> ring/field_simp -> positivity -> omega/linarith/nlinarith -> gcongr -> grind -> contrapose -> by_cases`) returning exact `proof_trace` & `tactic_used` |
| `tac_contrapose` | `contrapose` | Proves propositional & arithmetic implications via contraposition (`P -> Q` via `not Q -> not P`) and rejects invalid implications fail-closed |
| `tac_exfalso` | `exfalso` | Proves arbitrary goals from contradictory hypotheses (linear/integer/propositional) and rejects consistent hypotheses fail-closed |
| `tac_congr` | `congr` | Proves multi-argument structural congruence (`f(a+b, c*1) = f(b+a, c)`) by discharging each argument subgoal and rejecting arity mismatch or unproven args fail-closed |
| `tac_calc` | `calc` | Fail-closed multi-step equational & inequality chains (e.g., `(a+b)^2 = a^2+2*a*b+b^2 >= 4*a*b`, AM-GM-QM), rejecting any broken link |
| `tac_by_cases` | `by_cases` | Automated arithmetic (`x >= 0` / `x < 0`) and propositional case-splitting prover, rejecting unprovable goals |
| `tac_induction_poly` | `induction n with` | Symbolic polynomial mathematical induction prover (Gauss sum, sum of squares, sum of cubes, sum of odds, `sum i*(i+1)*(i+2)`), rejecting false formulas |
| `tac_grind` / `grind_lint` | `grind` / `#grind_lint` | E-graph congruence closure (`a = b, f(b) = c ⊢ f(a) = c`) + satellite `ring` & `omega` + non-terminating rewrite linter (`f(x) → f(f(x))`) |
| `tac_ring` / `tac_field_simp` | `ring` / `field_simp` | Multivariate polynomial ring normalizer & rational denominator clearing with side-conditions |
| `tac_omega` / `tac_linarith` / `tac_nlinarith` | `omega` / `linarith` / `nlinarith` | Integer Presburger + GCD divisibility (`2x + 4y = 3 ⊢ false`), Farkas-certified rational linear arithmetic, and SOS nonlinear inequalities |
| `tac_simp` / `tac_simp_query` | `simp` / `simp?` | Algebraic/rewrite simplifier returning exact `"Try this: simp only [...]"` lemma traces |
| `tac_norm_num` | `norm_num` | Exact arbitrary-precision `bigint` normalization (`2^64`, `gcd`, RSA `mod_pow`, Pell, Mersenne primes) |
| `tac_tauto` / `tac_decide` | `tauto` / `decide` | Classical propositional tautology prover with countermodels & finite-domain `forall`/`exists` decision procedure |
| `verify_termination` / `verify_algebraic_laws` | `termination_by` / `Mathlib` laws | Lexicographic well-founded termination verifier & finite Group/Ring/Field/Lattice axiom verifier (`Z/37Z`, `Z/35Z`, `Z/32Z`, `Z/31Z`, `Z/27Z`, `Z/28Z`, `Z/19Z`, `Z/15Z`, `Z/16Z`, `D4`, `Z/3Z x Z/3Z`, `Z/13Z`, `Z/10Z`, `Z/11Z`, `Z/8Z`, `Z/7Z`, `Z/4Z`, Klein-4, Boolean Lattice, `S3`) |
| `tools/pbprove.sapp` | `lake build` / CLI prover | `pblang run tools/pbprove.sapp -- mathlib --json` (**`507` theorems, `0 sorry`**), `verify_base64`, `verify_cosine`, `verify_harley_seal`, `verify_myers`, `verify_worksteal`, `verify_softmax`, `verify_size`, `verify_bitop`, `verify_csr`, `verify_unroll`, `verify_simd_bounds`, `abbrev_ring`, `polyrith`, `decide_range`, `verify_monotonic`, `push_neg`, `linear_combination`, `proof_carry`, `positivity`, `gcongr`, `aesop`, `contrapose`, `exfalso`, `congr`, `calc`, `by_cases`, `induct`, and `bench --json` |

### Multi-Core OS Threads, Memory Tuning & Zero-GC Hot Loops

```bash
# Control host worker threads and adaptive GC heap watermark (in MiB)
PBLANG_WORKERS=8 PBLANG_GC_WATERMARK_MB=512 pblang run pipeline.sapp --allow-all

# Measure real hardware throughput (SIMD, BitNet mul=0, SHA-256) and audit reuse health
pblang run tools/pbperf.sapp -- bench --quick
pblang run tools/pbreuse_audit.sapp --allow-all -- --json --strict
```

```pblang
// 1. Real OS threads via built-in spawn + join_all
let h1 = spawn(fn() { return 20 * 2; });
let h2 = spawn(fn() { return 1 + 1; });
let parts = join_all([h1, h2]);                    // [40, 2]

// 2. Deterministic multi-core map-reduce (drift == 0.0, auto-falls back safely when len < 256)
let PS = import("stdlib:runtime/sovereign_parallel_stream_engine.sapp");
let mr = PS.par_map_reduce(items, fn(x) { return x * x; }, fn(a, b) { return a + b; }, 0, 8, map{ os_threads: true });

// 3. Micro-benchmark with p50/p95/p99 percentiles via prof_bench
let PD = import("stdlib:devtools/sovereign_profiler_docgen_suite.sapp");
let st = PD.prof_bench("kernel", 200, fn() { return f64buf_norm(a); });

// 4. Native FFI & @nogc allocation-free inner loop
let libc = ffi_load("libc.so.6");
let pid = ffi_call_typed(libc, "getpid", "()->i32", []);

@nogc
fn fast_dot(xs, ys, n) {
    let acc = 0.0;
    let i = 0;
    while i < n {
        acc = acc + xs[i] * ys[i];
        i = i + 1;
    }
    return acc;
}
```

---

## 7. High-Signal Standard Library Modules (`stdlib:...`)

| Domain | Import Path |
| :--- | :--- |
| **`PB-NooGraph v6.5.0` Total-Sweep Planner & Certifier, Parallel/SIMD Planner, 5-Axis Dominance Gate, Size Budget Planner, Telemetry Auditor, All-10-Backend Router, 8-Silicon Compiler, Cross-OS Resources, Deforestation & Anti-TOCTOU/CWE Fabric** | `stdlib:compiler/pb_noograph_core.sapp` · `stdlib:compiler/pb_noograph_security_fabric.sapp` |
| **0-Import Leaf Micro-Kernels & Engine Contracts** | `stdlib:core/sovereign_engine_contracts.sapp` · `stdlib:math/sovereign_lean_auto_tactics.sapp` · `stdlib:core/binary_codec.sapp` · `stdlib:core/text_primitives.sapp` · `stdlib:core/cli_common.sapp` · `stdlib:civil_date.sapp` |
| **Human-First Easy, Prelude & DateTime/TZ/Codecs** | `stdlib:easy.sapp` · `stdlib:prelude.sapp` · `stdlib:core/sovereign_datetime_tz_codec_kit.sapp` · `stdlib:core/sovereign_datetime_workflow.sapp` |
| **OS, BSD/Device Adapter & Multi-Core Governor** | `stdlib:os/universal_device_adapter.sapp` · `stdlib:core/sovereign_multicore_resource_governor.sapp` · `stdlib:os/universal_resource_and_memory_governor.sapp` · `stdlib:os/morphboot_uefi_tpm2_ring0_aot.sapp` |
| **Parallel Streams, HNSW ANN, Perf, Collections & Graph/DP** | `stdlib:runtime/sovereign_parallel_stream_engine.sapp` · `stdlib:perf/sovereign_hw_peak_engine.sapp` · `stdlib:collections/sovereign_collections.sapp` · `stdlib:algorithms/sovereign_graph_algo_kit.sapp` |
| **DataFrames, SQL-Lite, Formats & SynthData** | `stdlib:data/sovereign_dataframe_sql_engine.sapp` · `stdlib:data/sovereign_synthetic_data_generator.sapp` · `stdlib:ai/sovereign_synthetic_data_generator.sapp` · `stdlib:data/sovereign_dataset_pipeline.sapp` · `stdlib:formats/sovereign_formats_codec.sapp` |
| **Search / Sharded BM25 & Visual Design UI** | `stdlib:search/sovereign_bm25_rag_index.sapp` · `stdlib:ui/sovereign_design_system.sapp` · `stdlib:ui/sovereign_icon_theme_kit.sapp` |
| **AI, BitNet PBW v1/v2, Compression & Bayes** | `stdlib:ai/sovereign_bitnet_checkpoint_loader.sapp` · `stdlib:ai/sovereign_noophyon_pbw_v8.sapp` · `stdlib:ai/sovereign_pbw_v2_nary_compress.sapp` · `stdlib:ai/sovereign_probabilistic_bayes.sapp` · `stdlib:ai/multimodal_perception_nd.sapp` · `stdlib:ai/weights_programming_and_labeling.sapp` · `stdlib:ai/quantum_heterogeneous_perception.sapp` |
| **Security, Shield AV, Guardrails & PQC** | `stdlib:security/sovereign_realtime_shield_av.sapp` · `stdlib:security/sovereign_human_guardrails.sapp` · `stdlib:security/sovereign_zero_trust_kit.sapp` · `stdlib:pqc_mlkem768.sapp` · `stdlib:crypto/physics_bound_3family_its.sapp` · `stdlib:safety_guard.sapp` |
| **Networking (`TLS 1.3`, `HTTP/2/3`, `CIDR`, `Web`)** | `stdlib:tls.sapp` · `stdlib:net/sovereign_net_cidr_dns_kit.sapp` · `stdlib:net/sovereign_web_api_kit.sapp` · `stdlib:net/http2_http3_adaptive.sapp` |
| **Databases (`PBDB`, `Postgres`, `MSSQL`, `MySQL`)** | `stdlib:db/sovereign_unified_db.sapp` · `stdlib:db/postgres_wire_v3.sapp` |
| **Math, Lean-4.36 Prover, Physics/Chem & Quantum (`Q0 → Q3`)** | `stdlib:math/sovereign_lean_auto_tactics.sapp` · `stdlib:math/lean_cic_prover.sapp` · `stdlib:mathematics.sapp` · `stdlib:math.sapp` · `stdlib:science/sovereign_physics_units_chem.sapp` · `stdlib:quantum_computing.sapp` · `stdlib:quantum/reversible_qmorph_compiler.sapp` |
| **Stage-4 Native x64/PE64/ARM64/Sub-32/WASM, Profiler, DocGen, Isolated Testing & Static** | `stdlib:native/codegen_x64.sapp` · `stdlib:native/codegen_pe64.sapp` · `stdlib:native/codegen_arm64.sapp` · `stdlib:native/codegen_sub32.sapp` · `stdlib:codegen_wasm.sapp` · `stdlib:devtools/sovereign_pure_runtime.sapp` · `stdlib:testing/sovereign_isolated_test_runner.sapp` · `stdlib:devtools/sovereign_profiler_docgen_suite.sapp` · `stdlib:devtools/sovereign_ssot_advisor.sapp` · `stdlib:testing/sovereign_test_suite.sapp` · `stdlib:static_checker.sapp` · `stdlib:polyglot_universal.sapp` |

---

## 8. Critical Pitfalls for Humans & LLMs (Read Before Generating Code!)

| # | Common Mistake (Don't) | Correct PBLang (Do) | Why |
| :--- | :--- | :--- | :--- |
| 1 | `{ a: 1, b: 2 }` | `map{ a: 1, b: 2 }` | `{ ... }` is a code block; maps **always** require `map{ ... }`. |
| 2 | `&&`, `\|\|`, `!` | `and`, `or`, `not` | Boolean logic uses readable word operators. |
| 3 | `let pub = ...;` | `let is_pub = ...;` | `pub` is a reserved keyword; do not use it as an identifier. |
| 4 | `ffi_open("libc.so.6")` | `ffi_load("libc.so.6")` | Native FFI library loader builtin is `ffi_load`. |
| 5 | `is_str(v)` | `is_string(v)` | String type predicate builtin is `is_string(v)`. |
| 6 | `try { ... } catch { ... }` | `try { ... } catch e { ... }` or `try expr catch nil` | Block `catch` binds an error variable `e`; expression `try` takes a fallback value. |
| 7 | Skipping static checks | Run `pblang check file.sapp` and `pblang lint file.sapp` | Verifies syntax, contracts, `@nogc`, and strict lint cleanly (`0 error(s), 0 warning(s)`). |
| 8 | `import("stdlib/math.sapp")`, `import("../x.sapp")`, dynamic `"stdlib:" + name`, or cyclic imports | Always use canonical static `import("stdlib:...")` | Canonical `stdlib:` paths resolve cleanly across `--sandbox`, installed binaries, and `tools/pbreuse_audit.sapp`, with zero fragile relative jumps or circular dependencies. |

> **Smart Non-Blocking SSOT Advisor (`pblang lint` + `stdlib:devtools/sovereign_ssot_advisor.sapp`):**  
> Running `pblang lint file.sapp` automatically runs a fast (`~0.04 ms/file`), **non-blocking** reuse pass (`[ssot-hint:...]`, exit `0` by default) that flags shadowed builtins (`_clamp` → `num_clamp`), duplicated leaf helpers (`binary_codec`/`text_primitives`/`cli_common`/`civil_date`), fragile imports, high coupling (`>= 8` imports), and cross-file duplicates. Mark intentionally standalone files with `// @standalone-ssot` (or single helpers with `// @allow-dup`), pass `--no-ssot` to hide hints, or `--strict-ssot` to enforce in CI.

---

## 9. Minimal Self-Contained Test Template & Smart Isolated Test Runner

### Running Smart, Isolated Tests in ANY Project (`tools/pbtest_isolated.sapp` & `pbflow test`)

Every project can run fast, least-privilege, headless isolated tests powered by the 0-import `stdlib:testing/sovereign_isolated_test_runner.sapp` engine — guaranteeing:
- **Least-privilege auto-sandbox classification**: pure tests automatically run under `--sandbox`, with optional explicit `// @test-caps: sandbox | stdlib | fs | fs_exec | allow_all` pragmas (or `--strict-sandbox` to force sandbox everywhere).
- **Zero GUI / desktop leakage**: `DISPLAY`, `XAUTHORITY`, and `WAYLAND_DISPLAY` are automatically unset (`PBLANG_TEST_ISOLATED=1`), and `tests/live/` GUI/live probes are skipped by default.
- **Auto-cleaned per-test `TMPDIR` & post-run hygiene check**: each test runs with an ephemeral `/tmp/pbtest_iso_...` `TMPDIR` deleted immediately after execution, followed by a project-root cleanliness check (`hygiene_clean == true`).

```bash
# Run all tests in ANY project in parallel with automatic isolation & JSON summary:
pblang run tools/pbtest_isolated.sapp --allow-all -- --root /path/to/my_project --workers 4 --json

# Run only tests affected by git changes, with strict sandboxing & 10s per-test timeout:
pblang run tools/pbtest_isolated.sapp --allow-all -- --root . --changed --strict-sandbox --timeout 10

# Or launch via the human-first pbflow CLI:
pblang run tools/pbflow.sapp -- test --workers 4 --changed
```

```pblang
// tests/my_feature_test.sapp
// @test-caps: sandbox
let Mod = import("src/my_feature.sapp");

let passed = 0;
let failed = 0;

fn check(name, cond, detail = "") {
    if cond {
        passed = passed + 1;
        println("  [PASS] " + name + (if len(detail) > 0 { " :: " + detail } else { "" }));
    } else {
        failed = failed + 1;
        println("  [FAIL] " + name + (if len(detail) > 0 { " :: " + detail } else { "" }));
    }
}

check("T01: basic behavior", Mod.compute(21) == 42, "got=42");
println("RESULT: " + str(passed) + "/" + str(passed + failed) + " PASSED");
assert(failed == 0, "Test suite failed");
```
