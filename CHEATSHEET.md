# PBLang Cheat Sheet (for Humans & LLMs)

> **Version:** `PBLang 5.21.0` · **File extension:** `.sapp` · **Zero external runtime dependencies**  
> Designed as a single-page, high-signal reference so both **human developers** and **LLMs / AI coding agents** can write idiomatic, compile-clean `.sapp` code on the first try.

---

## 1. CLI Essentials

```bash
pblang run app.sapp                      # Execute a .sapp program
pblang run app.sapp --sandbox            # Execute in capability sandbox (stdlib only, no host I/O)
pblang -e 'println(6 * 7);'              # Evaluate inline PBLang code
pblang repl                              # Launch interactive REPL
pblang check app.sapp                    # Static type, safety & @nogc check (0 errors = ready)
pblang lint app.sapp                     # Pure-PBLang strict static lint + Levenshtein hints (tools/pblint.sapp)
pblang test tests/                       # Run test suite (--coverage for HTML/JSON coverage)
pblang fmt --write app.sapp              # Format .sapp source files
pblang build app.sapp -o app --aot-native # Build standalone native executable
pblang build app.sapp --target wasm      # Cross-compile (x64, pe64, arm64, wasm, android-apk, rv32, ...)
pblang lsp                               # Start JSON-RPC 2.0 Language Server
pblang doctor --json                     # Pure-PBLang runtime/SIMD/hardware diagnostics (tools/pbdoctor.sapp)
pblang run tools/pbflow.sapp -- guide    # Human-first scaffolding, lab_audit, override-demo & privacy audit
pblang run tools/pbdesign.sapp -- themes # Sovereign Visual Design System (10 AAA themes, TUI/HTML/DrawList)
pblang run tools/pbperf.sapp -- bench    # Hardware-near-peak SIMD/BitNet/SHA-256 speed profiler & advisor
pblang run tools/pbbench.sapp -- --self  # Pure-PBLang micro-benchmark runner (min/avg/median/p95/ops_sec)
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
// main.sapp
let MU = import("math_utils.sapp");           // Relative or workspace path
let Pre = import("stdlib:prelude.sapp");      // Unified ergonomic prelude
let M  = import("stdlib:math.sapp");          // Standard library import
println(MU.square(7));                        // 49
```

---

## 3. Essential Built-In Functions

| Category | Built-ins |
| :--- | :--- |
| **I/O & Debug** | `println(v)`, `print v;`, `assert(cond, msg)` |
| **Types & Strings** | `str(v)`, `to_int(v)`, `to_float(v)`, `len(v)`, `is_map(v)`, `is_array(v)`, `is_string(v)`, `str_trim(s)`, `str_trim_start(s)`, `str_trim_end(s)`, `str_lower(s)`, `str_upper(s)`, `str_split(s, sep)`, `str_lines(s)`, `str_slice(s, start, end)`, `str_replace(s, old, new)`, `str_contains(s, sub)`, `str_starts_with(s, pre)`, `str_ends_with(s, suf)`, `str_index_of(s, sub)`, `str_last_index_of(s, sub)`, `str_count(s, sub)`, `str_reverse(s)`, `chr(cp)`, `ord(s)` |
| **Bytes & UTF-8** | `str_to_bytes(s)`, `bytes_to_str(arr)`, `bytes_new(n)`, `bytes_concat(a, b)`, `bytes_xor(a, b)`, `bytes_fill(n, b)`, `bytes_index_of(hay, nd)`, `bytes_to_array(b)` |
| **Arrays & Maps** | `push(arr, v)`, `pop(arr)`, `array_contains(a, v)`, `array_index_of(a, v)`, `array_reverse(a)`, `array_slice(a, s, e)`, `array_concat(a, b)`, `array_fill(n, v)`, `array_clone(a)`, `map_has(m, k)`, `map_get(m, k, def)`, `map_keys(m)`, `map_values(m)`, `map_entries(m)`, `map_merge(a, b)`, `map_clone(m)` |
| **Math, Vector & BitNet** | `num_floor`, `num_ceil`, `num_abs`, `num_sqrt`, `num_clamp`, `num_lerp`, `num_round_dec`, `num_sign`, `num_isfinite`, `num_isnan`, `num_hypot`, `sin`, `cos`, `time_ms()`, `f64buf_from_array/to_array/add/sub/mul/scale/axpy/norm/cosine/softmax/rms_norm/argmax/matvec`, `bitnet_pack_ternary`, `bitnet_matvec` (`mul=0`) |
| **JSON & Crypto** | `json_parse(s)`, `json_stringify(v)`, `sha256(v)`, `sha512(v)`, `hmac_sha256(k, m)`, `csprng_hex(n)` |
| **Filesystem & OS** | `fs_exists(p)`, `fs_stat(p)`, `fs_is_file(p)`, `fs_is_dir(p)`, `fs_size(p)`, `fs_read(p)`, `fs_write(p, s)`, `fs_read_bytes(p)`, `fs_write_bytes(p, arr)`, `fs_remove(p)`, `fs_listdir(dir)` (alias `fs_list`), `fs_temp_dir()`, `os_pid()`, `hardware_probe()` |
| **Process & Env** | `env_get(k)`, `proc_spawn_wait(bin, argv)`, `os_exit(code)` |
| **Native FFI** | `ffi_load(lib)`, `ffi_call_typed(handle, sym, sig, args)` |

---

## 4. Native FFI & `@nogc` Systems Programming

```pblang
let libc = ffi_load("libc.so.6");
let pid = ffi_call_typed(libc, "getpid", "()->i32", []);
println("PID: " + str(pid));
```

```pblang
@nogc
fn fast_dot(a, b, n) {
    let acc = 0.0;
    let i = 0;
    while i < n {
        acc = acc + a[i] * b[i];
        i = i + 1;
    }
    return acc;
}
```

---

## 5. High-Signal Standard Library Modules (`stdlib:...`)

| Domain | Import Path |
| :--- | :--- |
| **Human-First Easy, Prelude & DateTime/TZ/Codecs** | `stdlib:easy.sapp` · `stdlib:prelude.sapp` · `stdlib:core/sovereign_datetime_tz_codec_kit.sapp` · `stdlib:core/sovereign_datetime_workflow.sapp` |
| **OS, BSD/Device Adapter & Multi-Core Governor** | `stdlib:os/universal_device_adapter.sapp` · `stdlib:os/sovereign_multicore_resource_governor.sapp` · `stdlib:os/universal_resource_and_memory_governor.sapp` · `stdlib:os/morphboot_uefi_tpm2_ring0_aot.sapp` |
| **Parallel Streams, HNSW ANN, Perf & Graph/DP** | `stdlib:runtime/sovereign_parallel_stream_engine.sapp` · `stdlib:perf/sovereign_hw_peak_engine.sapp` · `stdlib:algorithms/sovereign_graph_algo_kit.sapp` |
| **DataFrames, SQL-Lite, Formats & SynthData** | `stdlib:data/sovereign_dataframe_sql_engine.sapp` · `stdlib:data/sovereign_synthetic_data_generator.sapp` · `stdlib:data/sovereign_dataset_pipeline.sapp` · `stdlib:formats/sovereign_formats_codec.sapp` |
| **Search / Sharded BM25 & Visual Design UI** | `stdlib:search/sovereign_bm25_rag_index.sapp` · `stdlib:ui/sovereign_design_system.sapp` · `stdlib:ui/sovereign_icon_theme_kit.sapp` |
| **AI, BitNet PBW v1/v2, Compression & Bayes** | `stdlib:ai/sovereign_bitnet_checkpoint_loader.sapp` · `stdlib:ai/sovereign_noophyon_pbw_v8.sapp` · `stdlib:ai/sovereign_pbw_v2_nary_compress.sapp` · `stdlib:ai/sovereign_probabilistic_bayes.sapp` · `stdlib:ai/multimodal_perception_nd.sapp` · `stdlib:ai/weights_programming_and_labeling.sapp` · `stdlib:ai/quantum_heterogeneous_perception.sapp` |
| **Security, Shield AV, Guardrails & PQC** | `stdlib:security/sovereign_realtime_shield_av.sapp` · `stdlib:security/sovereign_human_guardrails.sapp` · `stdlib:security/sovereign_zero_trust_kit.sapp` · `stdlib:pqc_mlkem768.sapp` · `stdlib:crypto/physics_bound_3family_its.sapp` · `stdlib:safety_guard.sapp` · `stdlib:parseltongue.sapp` |
| **Networking (`TLS 1.3`, `HTTP/2/3`, `CIDR`, `Web`)** | `stdlib:tls.sapp` · `stdlib:net/sovereign_net_cidr_dns_kit.sapp` · `stdlib:net/sovereign_web_api_kit.sapp` · `stdlib:net/http2_http3_adaptive.sapp` |
| **Databases (`PBDB`, `Postgres`, `MSSQL`, `MySQL`)** | `stdlib:db/sovereign_unified_db.sapp` · `stdlib:db/postgres_wire_v3.sapp` |
| **Math, Physics/Chem & Quantum (`Q0 → Q3`)** | `stdlib:mathematics.sapp` · `stdlib:math.sapp` · `stdlib:science/sovereign_physics_units_chem.sapp` · `stdlib:quantum_computing.sapp` · `stdlib:quantum/reversible_qmorph_compiler.sapp` |
| **Profiler, DocGen, JSON Schema, Testing & Static** | `stdlib:devtools/sovereign_profiler_docgen_suite.sapp` · `stdlib:testing/sovereign_test_suite.sapp` · `stdlib:static_checker.sapp` · `stdlib:polyglot_universal.sapp` |

---

## 6. Critical Pitfalls for Humans & LLMs (Read Before Generating Code!)

| Common Mistake (Don't) | Correct PBLang (Do) | Why |
| :--- | :--- | :--- |
| `{ a: 1, b: 2 }` | `map{ a: 1, b: 2 }` | `{ ... }` is a code block; maps **always** require `map{ ... }`. |
| `&&`, `\|\|`, `!` | `and`, `or`, `not` | Boolean logic uses readable word operators. |
| `let pub = ...;` | `let is_pub = ...;` | `pub` is a reserved keyword; do not use it as an identifier. |
| `ffi_open("libc.so.6")` | `ffi_load("libc.so.6")` | Native FFI library loader builtin is `ffi_load`. |
| `is_str(v)` | `is_string(v)` | String type predicate builtin is `is_string(v)`. |
| `try { ... } catch { ... }` | `try { ... } catch e { ... }` or `try expr catch nil` | Block `catch` binds an error variable `e`; expression `try` takes a fallback value. |
| Calling `pblang` without checking | Run `pblang check file.sapp` first | Verifies syntax, contracts, and `@nogc` cleanly (`0 error(s), 0 warning(s)`). |

---

## 7. Minimal Self-Contained Test Template

```pblang
// tests/my_feature_test.sapp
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
