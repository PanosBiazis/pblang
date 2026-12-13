# PBLang Cheat Sheet (for Humans & LLMs)

> **Version:** `PBLang 5.29.0` · **File extension:** `.sapp` · **Zero external runtime dependencies**  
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
pblang run tools/pbprove.sapp -- mathlib --json  # PBMathlib 217+ Lean-4.36-class prover (221 verified theorems, 0 sorry)
pblang run tools/pbprove.sapp -- bench --json    # Automated tactic latency benchmark (positivity/gcongr/aesop/contrapose/exfalso/congr/calc/by_cases/induct/grind/ring/omega/linarith/nlinarith/simp/norm_num/tauto/decide)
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
| **Tier 2: 0-Import Leaf Micro-Kernels** | `1` leaf import · `0` transitive deps | `PBMathlib 217+` Lean-4.36-class automated theorem proving (`positivity`/`gcongr`/`aesop_lite`/`contrapose`/`exfalso`/`congr`/`calc`/`by_cases`/`induction`/`grind`/`ring`/`field_simp`/`omega`/`linarith`/`nlinarith`/`simp`/`norm_num`/`tauto`/`decide`/`verify_termination`/`verify_algebraic_laws`), 3-Tier engine contracts / fault containment / dual-mode differential verifier, smart isolated least-privilege test runner, binary wire framing, ASCII/escape/edit-distance helpers, CLI args/boxes, civil dates | `stdlib:math/sovereign_lean_auto_tactics.sapp` · `stdlib:core/sovereign_engine_contracts.sapp` · `stdlib:testing/sovereign_isolated_test_runner.sapp` · `stdlib:core/binary_codec.sapp` · `stdlib:core/text_primitives.sapp` · `stdlib:core/cli_common.sapp` · `stdlib:civil_date.sapp` |
| **Tier 3A: Ergonomic / Functional Layers** | `1` self-contained `0`-import module | Batteries-included files/CSV/config/BM25/redact/TUI (`easy.sapp`) vs monadic `ok`/`err`/combinators/formatters (`prelude.sapp`) | `stdlib:easy.sapp` vs `stdlib:prelude.sapp` |
| **Tier 3B: Full-Stack Domain Engines** | `0`-import domain engines (no cross-engine tangle) | Full RFC-3339/IANA TZ/Base32/58/Glob, multi-core governance/rate-limiting, SQL-Lite DataFrames, B-Tree/LRU/Deque collections, synthetic data generation | `stdlib:core/sovereign_datetime_tz_codec_kit.sapp` · `stdlib:core/sovereign_multicore_resource_governor.sapp` · `stdlib:data/sovereign_dataframe_sql_engine.sapp` · `stdlib:collections/sovereign_collections.sapp` |
| **Tier 3C: Disambiguating Similar Names** | Pick exact domain engine — never import both blindly | `ai/sovereign_synthetic_data_generator.sapp` = ML training/curriculum corpus generator (`AI`-focused); `data/sovereign_synthetic_data_generator.sapp` = universal 64-lang / 28-script / 12-modality structured dataset & `sdg_audit_quality` generator | `stdlib:ai/sovereign_synthetic_data_generator.sapp` vs `stdlib:data/sovereign_synthetic_data_generator.sapp` |

---

## 5. Honest Architecture & Dependencies Truth Table

| Runtime / Layer | Source Location | Static / Linked Dependencies | Optional Lazy `dlopen` | Rust / Shell-Out |
| :--- | :--- | :--- | :--- | :--- |
| **Stage-3 Host Runtime (`pblang`)** | `runtime_stage3/` (Pure C99 host VM + x64 JIT/OSR + AVX2/FMA/SHA-NI + CLI; `0` C LOC changed in `v5.29.0`) | **ONLY `libc.so.6` + `libm.so.6`** (`ldd` verified) | OpenSSL, SQLite3, X11, FreeType, zlib, OpenCL (lazy `zr_ocl_get()` avoids ~90 MB cold RSS on CPU `hpc_gemm`) | **`0` Rust** (`0` `_ZN` symbols in active `pblang`), **`0` `system()` / `popen()`** |
| **Stage-4 Native ELF64 (`sovereign_pure_runtime` + `codegen_x64`)** | `stdlib/devtools/sovereign_pure_runtime.sapp` · `stdlib/native/codegen_x64.sapp` | **`0` C, `0` Rust, `0` libc, `0` `.so`** (static x86-64 ELF64 using direct Linux syscalls + **Universal Granlund-Montgomery Magic-Multiplier `/` & `%`**, **Hardware 32-bit `rol`/`ror` & Mask Elision**, **SIB `disp8` Folding**, **Branchless `min3`/`max3` `CMOV` Chains**, **256-bit AVX2+FMA / SSE4.2 CRC32C / Stencil5 / FFT & Zero-Libc Linux `clone`+`futex` Multi-Core Intrinsics (`s4_bytes_fill/fill_linear/fill_lut4/crc32_ieee/crc32c`, `s4_f64_stencil5/fft_stage`, `s4_nproc`, `s4_parallel_gemm`, `s4_parallel_for`, `s4_f64_dot/sum/axpy/gemm/transpose/matvec`, `s4_bytes_count/xor`, `s4_i64_popcnt/ctz/clz`)**, **Automatic Leaf Inlining**, **Loop-Invariant 64-bit Constant Hoisting**, **Frame-Pointer-Free Recursive Prologues**, **8–9 GPR Register Allocator**, **Tail Call Optimization (TCO)**, **Leaf XMM-Pinning (`xmm8..xmm15`)**, **`f64_gt/ge/min/max`**, **0-Libc Native Heap Buffers (`s4_bytes_*`/`s4_i64_*`/`s4_f64_*`)**, **Direct XMM `f64` Lowering** & **Signed Power-of-2 Strength Reduction**) | None (100% freestanding static ELF64) | **`0` Rust**, **`0` C**, **`0` external deps** |
| **Standard Library & `60` CLI Tools** | `stdlib/`, `tools/` | **100% Pure `PBLang` (`.sapp`)** | None | **`0` Python, `0` Node.js, `0` Rust** |
| **Legacy Rust Workspace** | `crates/` + `Cargo.toml` | Archived reference bootstrap workspace only (not used by active `pblang` binary or releases) | — | Reference only |

---

## 6. Hardware-Near-Peak Optimization, Stage-4 Magic-Div / `rol` / AVX2 / 0-Libc Multi-Core & `PBMathlib 217+` Prover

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

### Stage-4 Universal Magic-Div, `rol`/`ror`, SIB `disp8`, `min3`/`max3` `CMOV`, 256-bit AVX2 / SSE4.2 CRC32C / FFT & 0-Libc Multi-Core Intrinsics (`stdlib:native/codegen_x64.sapp`)

When compiling standalone static zero-libc x86-64 ELF64 binaries via `codegen_x64.compile_fns(...)`, Stage-4 automatically lowers arbitrary compile-time constant signed `/` & `%` via **Granlund-Montgomery magic multipliers**, emits **hardware 32-bit `rol`/`ror` & 32-bit mask elision** (ChaCha20 ARX), performs **SIB `disp8` address folding** and **branchless `min3`/`max3` `CMOV` chains** (Levenshtein, Dijkstra), **inlines small side-effect-free leaf functions** (excluding recursive/loop helpers), **hoists loop-invariant 64-bit constants** out of hot inner loops (FNV-1a), emits **frame-pointer-free recursive prologues** (`ack`/`tak`/`fib`), preserves strict overflow traps under `set_overflow_check(true)`, packs **8–9 hot integer locals into GPR registers**, pins hot `f64` locals of leaf functions in dedicated SSE2 registers (`xmm8..xmm15`), eliminates stack growth on self-tail-recursive calls via **TCO**, provides **0-libc native heap buffers** backed by direct Linux `mmap`, and emits **256-bit AVX2+FMA, Slice-by-8 / SSE4.2 CRC32C, Stencil5, FFT, bit-op & zero-libc Linux `clone`+`futex` multi-core kernels**:

| Intrinsic / Optimization | Hardware / Syscall Operation | Description |
| :--- | :--- | :--- |
| Universal Granlund-Montgomery Magic `/` & `%` | `imul` high-half + `sar` + sign-correction (no `idiv`) | Replaces signed constant division & modulo for arbitrary divisors (`3, 5, 7, 10, 13, 17, 26, 97, 997, 1000000`, incl. negatives & 50-bit ints; respects `set_overflow_check(true)`) |
| Hardware 32-bit `rol`/`ror` & Mask Elision | `rol r32, imm8` / `ror r32, imm8` / 32-bit `add` | Lowers 32-bit rotate idioms and modular 32-bit adds directly to hardware instructions (RFC 8439 ChaCha20 1-round, 20-round & 100k quarter-rounds) |
| SIB `disp8` Folding & Branchless `min3`/`max3` `CMOV` | `[base + idx*scale + disp8]` + chained `cmp`/`cmovcc` | Folds constant offsets into SIB addressing and lowers 3-way min/max to branchless `cmov` chains (Levenshtein `200×200`, Dijkstra `V=100`) |
| `s4_bytes_fill(dst, n, val_u8)` | 256-bit AVX2 `vpbroadcastb` 64B/iter + ERMS `rep stosb` | 0-libc byte buffer fill with exact unaligned scalar tail (`[0, 1, 31, 32, 65, 4099]`) |
| `s4_bytes_fill_linear(dst, n, mul_u8, add_u8)` | 256-bit AVX2 `vpaddb` 64B/iter + scalar tail | 0-libc linear byte pattern fill `dst[i] = (i * mul_u8 + add_u8) & 255` |
| `s4_bytes_fill_lut4(dst, n, packed4_u32)` | 256-bit AVX2 `vpbroadcastd` 64B/iter + 4B/1B tail | 0-libc repeating 4-byte pattern fill (little-endian `packed4_u32`) |
| `s4_bytes_crc32_ieee(ptr, n)` | Slice-by-8 with cached 8 KiB `mmap` table (0-libc) | Exact unsigned IEEE 802.3 CRC-32 (`0xEDB88320`, `"123456789"` == `3421780262` = `0xCBF43926`) |
| `s4_bytes_crc32c(ptr, n)` | CPUID-guarded SSE4.2 4×-unrolled `crc32` + scalar fallback | Exact unsigned Castagnoli CRC-32C (`0x82F63B78`, `"123456789"` == `3808858755` = `0xE3069283`) |
| `s4_f64_stencil5(dst, src, rows, cols, weight_f64)` | 8-wide 256-bit AVX2 `vaddpd`/`vmulpd` + 4-wide/scalar tail & SSE2 | 0-libc 5-point 2D Jacobi/Laplace stencil `dst[r,c] = (up+down+left+right)*weight_f64` (`17×19`, `64×64×10`) |
| `s4_f64_fft_stage(re, im, n, flen, wlen_r, wlen_i)` | 4-wide 256-bit AVX2+FMA radix-2 butterfly + SSE2 fallback | 0-libc in-place Cooley-Tukey radix-2 FFT stage (`N=64`, `N=1024`) |
| `s4_nproc()` | Linux `SYS_sched_getaffinity` (`204`, 0-libc) | Returns online CPU hardware thread count clamped to `[1..64]` |
| `s4_parallel_gemm(A, B, C, m, k, n, nthreads)` | `SYS_mmap` + `SYS_clone` + `SYS_futex` + `SYS_munmap` + 4×8 AVX2+FMA | 0-libc multi-core dense FP64 GEMM across `1..nthreads` Linux OS threads with zero stack leak |
| `s4_parallel_for(start, end, threads, fn_ptr, ctx_ptr)` | `SYS_clone` + `SYS_futex` worker dispatch (0-libc) | Calls `fn_ptr(chunk_start, chunk_end, ctx_ptr, thread_id)` across parallel OS threads |
| Automatic Leaf Function Inlining | Call-site AST/IR expansion (leaf-only) | Inlines small pure leaf helpers directly into callers (Spectral-Norm `N=100` `1274219` & `N=500` `1274224`) while preserving recursive & loop helpers un-inlined |
| Branchless `CMOV` Lowering | `cmp` + `cmovcc` (dual-var & same-var) | Lowers `if a < k { lo = mid + 1; } else { hi = mid; }` and `if x < y { m = x; } else { m = y; }` branchlessly (Binary Search 10k; respects `set_overflow_check(true)`) |
| Loop-Invariant 64-bit Constant Hoisting | Pre-header `movabs` into preserved GPR | Hoists large 64-bit immediates out of hot inner loops (FNV-1a 1 MiB exact hash) |
| Frame-Pointer-Free Recursive Prologues | Minimal `sub rsp` / `add rsp` + register args | Eliminates redundant `rbp` frame-pointer traffic in recursive calls (`ack(3,6)==509`, `tak(18,12,6)==7`, `fib(28)==317811`) |
| `s4_f64_transpose(dst, src, rows, cols)` | 32×32 blocked 256-bit AVX2 4×4 transpose + scalar tail | 0-libc AVX2 matrix transpose with exact parity on unaligned `13×17`, `33×65`, and `128×128` matrices |
| `s4_f64_matvec(a, x, y, rows, cols)` | 4-row-unrolled 256-bit `vmovupd` + `vfmadd231pd` + tail | 0-libc AVX2+FMA matrix-vector multiply `y = A * x` (exact parity on unaligned `13×17` & `128×128`) |
| `s4_bytes_count(buf, n, byte_val)` | 2× unrolled 256-bit `vpbroadcastb` + `vpcmpeqb` + `vpmovmskb` + `popcnt` | 0-libc AVX2 byte-occurrence counter across any length `[0, 1, 31, 32, 33, 1027]` (e.g., DNA GC-count) |
| `s4_bytes_xor(dst, src, n)` | 2× unrolled 256-bit `vmovdqu` + `vpxor` + tail | 0-libc AVX2 in-place vectorized byte XOR (`dst ^= src`; round-trip parity on any unaligned length) |
| `s4_i64_popcnt(x)` / `s4_i64_ctz(x)` / `s4_i64_clz(x)` | CPUID-guarded `popcnt` (+ SWAR) / `bsf`+`cmovz` / `bsr`+`cmovz` | Direct 64-bit bit-count and trailing/leading zero-bit intrinsics (`0..64`, exact edge cases `0, 1, -1, 1<<62` + N-Queens `N=10` `724`) |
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
| `s4_bytes_alloc(n)` / `s4_bytes_get(buf, i)` / `s4_bytes_set(buf, i, v)` | `mmap` + `movzx`/`mov` byte | 0-libc native byte arrays (e.g., Sieve of Eratosthenes `100,000` → `9592` primes, zero `libc`) |
| `s4_i64_alloc(n)` / `s4_i64_get(buf, i)` / `s4_i64_set(buf, i, v)` | `mmap` + scaled `[reg + idx*8]` | 0-libc native `i64` arrays (e.g., native Quicksort `10,000` ints + binary search, zero `libc`) |
| `s4_f64_alloc(n)` / `s4_f64_get(buf, i)` / `s4_f64_set(buf, i, v)` | `mmap` + direct `movsd` XMM load/store | 0-libc native `f64` arrays (N-Body, Mandelbrot & 256-bit AVX2+FMA vector kernels, zero `libc`) |

### `PBMathlib 217+` Lean-4.36-Class Automated Theorem Prover (`stdlib:math/sovereign_lean_auto_tactics.sapp` & `tools/pbprove.sapp`)

Zero-import automated decision procedures and tactic engine (`0` external imports, `0` C LOC, `221` combined CIC + auto-proved theorems with `0 sorry`, covering positivity, generalized monotonicity congruence, `aesop_lite` proof search, classical identities, linear algebra, inequalities, number theory, algebra, induction & structured proof chains):

| Export / CLI | Lean-4.36 Equivalent | Capabilities |
| :--- | :--- | :--- |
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
| `tac_ring` / `tac_field_simp` | `ring` / `field_simp` | Multivariate polynomial ring normalizer (Sophie Germain, Chebyshev $T_4$, Heron, Vieta cubic, `det(AB)=det(A)det(B)`, Lagrange 3D, Euler 4-square) & rational denominator clearing with side-conditions |
| `tac_omega` / `tac_linarith` / `tac_nlinarith` | `omega` / `linarith` / `nlinarith` | Integer Presburger + GCD divisibility (`2x + 4y = 3 ⊢ false`), Farkas-certified rational linear arithmetic, and SOS nonlinear inequalities (3-var Jensen, 3-var AM-GM, 3D Cauchy-Schwarz) |
| `tac_simp` / `tac_simp_query` | `simp` / `simp?` | Algebraic/rewrite simplifier returning exact `"Try this: simp only [...]"` lemma traces |
| `tac_norm_num` | `norm_num` | Exact arbitrary-precision `bigint` normalization (`2^64`, `gcd`, RSA `mod_pow` round-trip, Pell `17^2-2*12^2=1`, Mersenne `is_prime(524287)=1` & `8191`, Diffie-Hellman `mod_pow` commutativity) |
| `tac_tauto` / `tac_decide` | `tauto` / `decide` | Classical propositional tautology prover with countermodels & finite-domain `forall`/`exists` decision procedure |
| `verify_termination` / `verify_algebraic_laws` | `termination_by` / `Mathlib` laws | Lexicographic well-founded termination verifier (Ackermann) & finite Group/Ring/Field/Lattice axiom verifier (`Z/13Z`, `Z/10Z`, `Z/11Z`, `Z/8Z`, `Z/7Z`, `Z/4Z`, Klein-4, Boolean Lattice, `S3`) |
| `tools/pbprove.sapp` | `lake build` / CLI prover | `pblang run tools/pbprove.sapp -- mathlib --json` (`221` theorems, `0 sorry`), `positivity`, `gcongr`, `aesop`, `contrapose`, `exfalso`, `congr`, `calc`, `by_cases`, `induct`, and `bench --json` |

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
| **Profiler, DocGen, JSON Schema, Isolated Testing, Stage-4 & Static** | `stdlib:testing/sovereign_isolated_test_runner.sapp` · `stdlib:devtools/sovereign_profiler_docgen_suite.sapp` · `stdlib:devtools/sovereign_ssot_advisor.sapp` · `stdlib:devtools/sovereign_pure_runtime.sapp` · `stdlib:native/codegen_x64.sapp` · `stdlib:testing/sovereign_test_suite.sapp` · `stdlib:static_checker.sapp` · `stdlib:polyglot_universal.sapp` |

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
