# PBLang Cheat Sheet (for Humans & LLMs)

> **Version:** `PBLang 5.7.0` · **File extension:** `.sapp` · **Zero external runtime dependencies**  
> Designed as a single-page, high-signal reference so both **human developers** and **LLMs / AI coding agents** can write idiomatic, compile-clean `.sapp` code on the first try.

---

## 1. CLI Essentials

```bash
pblang run app.sapp                      # Execute a .sapp program
pblang run app.sapp --sandbox            # Execute in capability sandbox (stdlib only, no host I/O)
pblang -e 'println(6 * 7);'              # Evaluate inline PBLang code
pblang repl                              # Launch interactive REPL
pblang check app.sapp                    # Static type, safety & @nogc check (0 errors = ready)
pblang test tests/                       # Run test suite (--coverage for HTML/JSON coverage)
pblang fmt --write app.sapp              # Format .sapp source files
pblang build app.sapp -o app --aot-native # Build standalone native executable
pblang build app.sapp --target wasm      # Cross-compile (x64, pe64, arm64, wasm, android-apk, rv32, ...)
pblang lsp                               # Start JSON-RPC 2.0 Language Server
pblang doctor                            # Inspect runtime, JIT, stdlib & hardware capabilities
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
let M  = import("stdlib:math.sapp");          // Standard library import
println(MU.square(7));                        // 49
```

---

## 3. Essential Built-In Functions

| Category | Built-ins |
| :--- | :--- |
| **I/O & Debug** | `println(v)`, `print v;`, `assert(cond, msg)` |
| **Types & Strings** | `str(v)`, `len(v)`, `is_map(v)`, `is_array(v)`, `str_trim(s)`, `str_lower(s)`, `str_upper(s)`, `str_split(s, sep)`, `str_slice(s, start, end)`, `str_contains(s, sub)`, `str_starts_with(s, pre)`, `str_ends_with(s, suf)`, `str_index_of(s, sub)` |
| **Bytes & UTF-8** | `str_to_bytes(s)`, `bytes_to_str(arr)` |
| **Arrays & Maps** | `push(arr, v)`, `pop(arr)`, `map_has(m, k)`, `map_keys(m)` |
| **Math & Time** | `num_floor(x)`, `num_ceil(x)`, `num_abs(x)`, `num_sqrt(x)`, `sin(x)`, `cos(x)`, `time_ms()` |
| **JSON & Crypto** | `json_parse(s)`, `json_stringify(v)`, `sha256(v)`, `sha512(v)` |
| **Filesystem** | `fs_exists(p)`, `fs_read(p)`, `fs_write(p, s)`, `fs_read_bytes(p)`, `fs_write_bytes(p, arr)`, `fs_remove(p)`, `fs_list(dir)` |
| **Process & Env** | `env_get(k)`, `proc_spawn_wait(bin, argv)`, `os_exit(code)` |
| **Native FFI** | `ffi_open(lib)`, `ffi_call_typed(handle, sym, sig, args)` |

---

## 4. Native FFI & `@nogc` Systems Programming

```pblang
let libc = ffi_open("libc.so.6");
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
| **Math & Symbolic CAS (`MSC2020`)** | `stdlib:mathematics.sapp` · `stdlib:math.sapp` |
| **AI Perception, Weights & Labeling** | `stdlib:ai/multimodal_perception_nd.sapp` · `stdlib:ai/weights_programming_and_labeling.sapp` |
| **Quantum Computing & Q-MORPH** | `stdlib:quantum_computing.sapp` · `stdlib:quantum/reversible_qmorph_compiler.sapp` |
| **Cryptography & PQC (`ML-KEM-768`)** | `stdlib:pqc_mlkem768.sapp` · `stdlib:crypto/physics_bound_3family_its.sapp` |
| **Networking (`TLS 1.3`, `HTTP/2/3`, `QUIC`)** | `stdlib:tls.sapp` · `stdlib:net/http2_http3_adaptive.sapp` |
| **Databases (`PBDB`, `Postgres`, `MSSQL`, `MySQL`)** | `stdlib:db/sovereign_unified_db.sapp` · `stdlib:db/postgres_wire_v3.sapp` |
| **OS, Bare-Metal & Resource Governor** | `stdlib:os/universal_resource_and_memory_governor.sapp` · `stdlib:os/morphboot_uefi_tpm2_ring0_aot.sapp` |
| **Security & Static Analysis** | `stdlib:safety_guard.sapp` · `stdlib:parseltongue.sapp` · `stdlib:static_checker.sapp` |

---

## 6. Critical Pitfalls for Humans & LLMs (Read Before Generating Code!)

| Common Mistake (Don't) | Correct PBLang (Do) | Why |
| :--- | :--- | :--- |
| `{ a: 1, b: 2 }` | `map{ a: 1, b: 2 }` | `{ ... }` is a code block; maps **always** require `map{ ... }`. |
| `&&`, `\|\|`, `!` | `and`, `or`, `not` | Boolean logic uses readable word operators. |
| `let pub = ...;` | `let is_pub = ...;` | `pub` is a reserved keyword; do not use it as an identifier. |
| `str_replace(s, a, b)` | Build with `str_split` / `str_slice` | `str_slice(s, start, end)` is the built-in substring primitive. |
| `chr(65)` | `bytes_to_str([65])` | Use `bytes_to_str([...])` / `str_to_bytes(s)` for byte conversions. |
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
