/* ============================================================================
 * pblang Sovereign Zero-Rust Native Runtime v3.0.0 — zr_buffers_taint_replay.h
 * Zero-Copy Shared Buffers (OBJ_BYTES / OBJ_F64BUF), VM Taint-Tracking Guards,
 * Per-Module Capability Map Parsing, Deterministic Flight-Recorder & Replay,
 * and VM Hotspot Profiler Reporting (Table / JSON / Flamegraph SVG).
 * ============================================================================ */
#ifndef PBLANG_ZR_BUFFERS_TAINT_REPLAY_H
#define PBLANG_ZR_BUFFERS_TAINT_REPLAY_H

#include "zr_vm_core.h"

#if (defined(__x86_64__) || defined(_M_X64)) && (defined(__GNUC__) || defined(__clang__)) && !defined(_WIN32) && !defined(__wasm__) && !defined(__EMSCRIPTEN__)
#include <immintrin.h>
#define ZR_BUF_X86_64_AVX2 1
#else
#define ZR_BUF_X86_64_AVX2 0
#endif

#ifndef ZR_HPC_TASK_FN_DEFINED
#define ZR_HPC_TASK_FN_DEFINED 1
typedef void (*ZrHpcTaskFn)(int tid, int num_threads, void *ctx);
#endif
static int zr_hpc_parallel_exec(int requested_threads, ZrHpcTaskFn fn, void *ctx);

/* ============================================================================
 * 1. Zero-Copy Typed Shared Buffers (`OBJ_BYTES`, `OBJ_F64BUF`)
 * ============================================================================ */

#ifndef IS_NIL
#define IS_NIL(v)    ((v).tag == VAL_NIL)
#define IS_BOOL(v)   ((v).tag == VAL_BOOL)
#define IS_NUM(v)    ((v).tag == VAL_NUM)
#define IS_STR(v)    is_obj_type((v), OBJ_STR)
#define IS_ARRAY(v)  is_obj_type((v), OBJ_ARRAY)
#define IS_MAP(v)    is_obj_type((v), OBJ_MAP)
#define IS_BYTES(v)  is_obj_type((v), OBJ_BYTES)
#define IS_F64BUF(v) is_obj_type((v), OBJ_F64BUF)
#endif

static bool bi_bytes_new(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc < 1 || argc > 2) {
        return vm_error(vm, "bytes_new(n_or_arr[, shared_bool]) expects 1 or 2 arguments");
    }
    bool shared = (argc >= 2) ? val_truthy(argv[1]) : true;
    if (IS_NUM(argv[0])) {
        int64_t n = (int64_t)argv[0].as.num;
        if (n < 0 || (uint64_t)n > (uint64_t)536870912u) {
            return vm_error(vm, "bytes_new(): length %lld out of range", (long long)n);
        }
        PbBytes *b = pb_bytes_new(vm, (size_t)n, shared);
        *out = val_obj(b);
        return true;
    }
    if (IS_ARRAY(argv[0])) {
        PbArray *arr = AS_ARRAY(argv[0]);
        PbBytes *b = pb_bytes_new(vm, arr->len, shared);
        uint8_t taint = argv[0].taint;
        for (size_t i = 0; i < arr->len; i++) {
            PbValue el = arr->items[i];
            if (!IS_NUM(el)) {
                return vm_error(vm, "bytes_new(): array element %zu is not a number", i);
            }
            taint |= el.taint;
            b->data[i] = (uint8_t)(((int64_t)el.as.num) & 0xFF);
        }
        *out = val_with_taint(val_obj(b), taint);
        return true;
    }
    if (IS_BYTES(argv[0])) {
        PbBytes *src = AS_BYTES(argv[0]);
        PbBytes *b = pb_bytes_new(vm, src->len, shared);
        if (src->len > 0) memcpy(b->data, src->data, src->len);
        *out = val_with_taint(val_obj(b), argv[0].taint);
        return true;
    }
    if (IS_STR(argv[0])) {
        PbStr *s = AS_STR(argv[0]);
        PbBytes *b = pb_bytes_new(vm, s->len, shared);
        if (s->len > 0) memcpy(b->data, s->chars, s->len);
        *out = val_with_taint(val_obj(b), argv[0].taint);
        return true;
    }
    return vm_error(vm, "bytes_new() expects byte count number or array");
}

static bool bi_bytes_from_str(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1 || !IS_STR(argv[0])) {
        return vm_error(vm, "bytes_from_str(s) expects 1 string");
    }
    PbStr *s = AS_STR(argv[0]);
    PbBytes *b = pb_bytes_new(vm, s->len, true);
    if (s->len > 0) memcpy(b->data, s->chars, s->len);
    *out = val_with_taint(val_obj(b), argv[0].taint);
    return true;
}

static bool bi_bytes_get(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_NUM(argv[1])) {
        return vm_error(vm, "bytes_get(buf, idx) expects (bytes, number)");
    }
    int64_t idx = (int64_t)argv[1].as.num;
    if (IS_BYTES(argv[0])) {
        PbBytes *b = AS_BYTES(argv[0]);
        if (idx < 0 || (size_t)idx >= b->len) {
            return vm_error(vm, "bytes_get(): index %lld out of bounds (len %zu)", (long long)idx, b->len);
        }
        *out = val_num((double)b->data[(size_t)idx]);
        return true;
    }
    if (IS_ARRAY(argv[0])) {
        PbArray *a = AS_ARRAY(argv[0]);
        if (idx < 0 || (size_t)idx >= a->len) {
            return vm_error(vm, "bytes_get(): index %lld out of bounds (len %zu)", (long long)idx, a->len);
        }
        PbValue el = a->items[(size_t)idx];
        if (!IS_NUM(el)) return vm_error(vm, "bytes_get(): array element is not numeric");
        *out = val_num((double)(((int64_t)el.as.num) & 0xFF));
        return true;
    }
    return vm_error(vm, "bytes_get() expects bytes buffer as argument 1");
}

static bool bi_bytes_set(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 3 || !IS_NUM(argv[1]) || !IS_NUM(argv[2])) {
        return vm_error(vm, "bytes_set(buf, idx, byte) expects (bytes, number, number)");
    }
    int64_t idx = (int64_t)argv[1].as.num;
    uint8_t byte_val = (uint8_t)(((int64_t)argv[2].as.num) & 0xFF);
    if (IS_BYTES(argv[0])) {
        PbBytes *b = AS_BYTES(argv[0]);
        if (b->obj.frozen) return vm_error(vm, "bytes_set(): cannot mutate frozen bytes buffer");
        if (idx < 0 || (size_t)idx >= b->len) {
            return vm_error(vm, "bytes_set(): index %lld out of bounds (len %zu)", (long long)idx, b->len);
        }
        b->data[(size_t)idx] = byte_val;
        *out = argv[0];
        return true;
    }
    if (IS_ARRAY(argv[0])) {
        PbArray *a = AS_ARRAY(argv[0]);
        if (a->obj.frozen) return vm_error(vm, "bytes_set(): cannot mutate frozen array");
        if (idx < 0 || (size_t)idx >= a->len) {
            return vm_error(vm, "bytes_set(): index %lld out of bounds (len %zu)", (long long)idx, a->len);
        }
        a->items[(size_t)idx] = val_num((double)byte_val);
        *out = argv[0];
        return true;
    }
    return vm_error(vm, "bytes_set() expects bytes buffer as argument 1");
}

static bool bi_bytes_slice(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc < 2 || argc > 3 || !IS_BYTES(argv[0]) || !IS_NUM(argv[1]) || (argc == 3 && !IS_NUM(argv[2]))) {
        return vm_error(vm, "bytes_slice(buf, start[, end]) expects (bytes, number[, number])");
    }
    PbBytes *b = AS_BYTES(argv[0]);
    int64_t len = (int64_t)b->len;
    int64_t s = (int64_t)argv[1].as.num;
    int64_t e = (argc == 3) ? (int64_t)argv[2].as.num : len;
    if (s < 0) s += len;
    if (e < 0) e += len;
    if (s < 0) s = 0;
    if (s > len) s = len;
    if (e < s) e = s;
    if (e > len) e = len;
    size_t slen = (size_t)(e - s);
    PbBytes *res = pb_bytes_new(vm, slen, true);
    if (slen > 0) memcpy(res->data, b->data + s, slen);
    *out = val_with_taint(val_obj(res), argv[0].taint);
    return true;
}

static bool bi_f64buf_new(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc < 1 || argc > 2) {
        return vm_error(vm, "f64buf_new(n_or_arr[, shared_bool]) expects 1 or 2 arguments");
    }
    bool shared = (argc >= 2) ? val_truthy(argv[1]) : true;
    if (IS_NUM(argv[0])) {
        int64_t n = (int64_t)argv[0].as.num;
        if (n < 0 || (uint64_t)n > (uint64_t)134217728u) {
            return vm_error(vm, "f64buf_new(): length %lld out of range", (long long)n);
        }
        PbF64Buf *b = pb_f64buf_new(vm, (size_t)n, shared);
        *out = val_obj(b);
        return true;
    }
    if (IS_ARRAY(argv[0])) {
        PbArray *arr = AS_ARRAY(argv[0]);
        PbF64Buf *b = pb_f64buf_new(vm, arr->len, shared);
        for (size_t i = 0; i < arr->len; i++) {
            PbValue el = arr->items[i];
            if (!IS_NUM(el)) {
                return vm_error(vm, "f64buf_new(): array element %zu is not a number", i);
            }
            b->data[i] = el.as.num;
        }
        *out = val_obj(b);
        return true;
    }
    if (IS_F64BUF(argv[0])) {
        PbF64Buf *src = AS_F64BUF(argv[0]);
        PbF64Buf *b = pb_f64buf_new(vm, src->len, shared);
        if (src->len > 0) memcpy(b->data, src->data, src->len * sizeof(double));
        *out = val_obj(b);
        return true;
    }
    return vm_error(vm, "f64buf_new() expects element count number or numeric array");
}

static bool bi_f64buf_get(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_F64BUF(argv[0]) || !IS_NUM(argv[1])) {
        return vm_error(vm, "f64buf_get(buf, idx) expects (f64buf, number)");
    }
    PbF64Buf *b = AS_F64BUF(argv[0]);
    int64_t idx = (int64_t)argv[1].as.num;
    if (idx < 0 || (size_t)idx >= b->len) {
        return vm_error(vm, "f64buf_get(): index %lld out of bounds (len %zu)", (long long)idx, b->len);
    }
    *out = val_num(b->data[(size_t)idx]);
    return true;
}

static bool bi_f64buf_set(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 3 || !IS_F64BUF(argv[0]) || !IS_NUM(argv[1]) || !IS_NUM(argv[2])) {
        return vm_error(vm, "f64buf_set(buf, idx, val) expects (f64buf, number, number)");
    }
    PbF64Buf *b = AS_F64BUF(argv[0]);
    if (b->obj.frozen) return vm_error(vm, "f64buf_set(): cannot mutate frozen f64buf");
    int64_t idx = (int64_t)argv[1].as.num;
    if (idx < 0 || (size_t)idx >= b->len) {
        return vm_error(vm, "f64buf_set(): index %lld out of bounds (len %zu)", (long long)idx, b->len);
    }
    b->data[(size_t)idx] = argv[2].as.num;
    *out = argv[0];
    return true;
}

#if ZR_BUF_X86_64_AVX2
static __attribute__((target("avx2,fma"))) double zr_f64_sum_avx2(const double *p, size_t n) {
    __m256d acc0 = _mm256_setzero_pd();
    __m256d acc1 = _mm256_setzero_pd();
    size_t i = 0;
    for (; i + 8u <= n; i += 8u) {
        acc0 = _mm256_add_pd(acc0, _mm256_loadu_pd(p + i));
        acc1 = _mm256_add_pd(acc1, _mm256_loadu_pd(p + i + 4u));
    }
    acc0 = _mm256_add_pd(acc0, acc1);
    for (; i + 4u <= n; i += 4u) {
        acc0 = _mm256_add_pd(acc0, _mm256_loadu_pd(p + i));
    }
    __m128d lo = _mm256_castpd256_pd128(acc0);
    __m128d hi = _mm256_extractf128_pd(acc0, 1);
    __m128d s2 = _mm_add_pd(lo, hi);
    double total = _mm_cvtsd_f64(_mm_add_sd(s2, _mm_unpackhi_pd(s2, s2)));
    for (; i < n; i++) total += p[i];
    return total;
}

static __attribute__((target("avx2,fma"))) double zr_f64_dot_avx2(const double *pa, const double *pb, size_t n) {
    __m256d acc0 = _mm256_setzero_pd();
    __m256d acc1 = _mm256_setzero_pd();
    size_t i = 0;
    for (; i + 8u <= n; i += 8u) {
        acc0 = _mm256_fmadd_pd(_mm256_loadu_pd(pa + i), _mm256_loadu_pd(pb + i), acc0);
        acc1 = _mm256_fmadd_pd(_mm256_loadu_pd(pa + i + 4u), _mm256_loadu_pd(pb + i + 4u), acc1);
    }
    acc0 = _mm256_add_pd(acc0, acc1);
    for (; i + 4u <= n; i += 4u) {
        acc0 = _mm256_fmadd_pd(_mm256_loadu_pd(pa + i), _mm256_loadu_pd(pb + i), acc0);
    }
    __m128d lo = _mm256_castpd256_pd128(acc0);
    __m128d hi = _mm256_extractf128_pd(acc0, 1);
    __m128d s2 = _mm_add_pd(lo, hi);
    double total = _mm_cvtsd_f64(_mm_add_sd(s2, _mm_unpackhi_pd(s2, s2)));
    for (; i < n; i++) total += pa[i] * pb[i];
    return total;
}
#endif

static bool bi_f64buf_sum(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1 || !IS_F64BUF(argv[0])) {
        return vm_error(vm, "f64buf_sum(buf) expects 1 f64buf");
    }
    PbF64Buf *b = AS_F64BUF(argv[0]);
    const double *p = b->data;
    size_t n = b->len;
#if ZR_BUF_X86_64_AVX2
    if (n >= 8u && zr_cpu_simd_level(NULL) >= ZR_SIMD_AVX2) {
        *out = val_num(zr_f64_sum_avx2(p, n));
        return true;
    }
#endif
    size_t i = 0;
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    for (; i + 4 <= n; i += 4) {
        s0 += p[i];
        s1 += p[i + 1];
        s2 += p[i + 2];
        s3 += p[i + 3];
    }
    double total = (s0 + s1) + (s2 + s3);
    for (; i < n; i++) total += p[i];
    *out = val_num(total);
    return true;
}

static bool bi_f64buf_dot(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_F64BUF(argv[0]) || !IS_F64BUF(argv[1])) {
        return vm_error(vm, "f64buf_dot(a, b) expects 2 f64bufs");
    }
    PbF64Buf *a = AS_F64BUF(argv[0]);
    PbF64Buf *b = AS_F64BUF(argv[1]);
    if (a->len != b->len) {
        return vm_error(vm, "f64buf_dot(): length mismatch (%zu vs %zu)", a->len, b->len);
    }
    const double *pa = a->data;
    const double *pb = b->data;
    size_t n = a->len;
#if ZR_BUF_X86_64_AVX2
    if (n >= 8u && zr_cpu_simd_level(NULL) >= ZR_SIMD_AVX2) {
        *out = val_num(zr_f64_dot_avx2(pa, pb, n));
        return true;
    }
#endif
    size_t i = 0;
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    for (; i + 4 <= n; i += 4) {
        s0 += pa[i] * pb[i];
        s1 += pa[i + 1] * pb[i + 1];
        s2 += pa[i + 2] * pb[i + 2];
        s3 += pa[i + 3] * pb[i + 3];
    }
    double total = (s0 + s1) + (s2 + s3);
    for (; i < n; i++) total += pa[i] * pb[i];
    *out = val_num(total);
    return true;
}

static bool bi_is_bytes(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    (void)vm;
    *out = val_bool(argc >= 1 && IS_BYTES(argv[0]));
    return true;
}

static bool bi_is_f64buf(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    (void)vm;
    *out = val_bool(argc >= 1 && IS_F64BUF(argv[0]));
    return true;
}

/* ---- Expanded Zero-Copy `bytes_*` Kernels (v5.8.0) ---- */

static bool bi_bytes_concat(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_BYTES(argv[0]) || !IS_BYTES(argv[1])) {
        return vm_error(vm, "bytes_concat(a, b) expects 2 bytes buffers");
    }
    PbBytes *a = AS_BYTES(argv[0]);
    PbBytes *b = AS_BYTES(argv[1]);
    if (a->len > (size_t)536870912u - b->len) {
        return vm_error(vm, "bytes_concat(): combined length exceeds 512 MiB limit");
    }
    size_t tot = a->len + b->len;
    uint8_t taint = argv[0].taint | argv[1].taint;
    vm_push_root(vm, argv[0]);
    vm_push_root(vm, argv[1]);
    PbBytes *res = pb_bytes_new(vm, tot, true);
    a = AS_BYTES(argv[0]);
    b = AS_BYTES(argv[1]);
    if (a->len > 0) memcpy(res->data, a->data, a->len);
    if (b->len > 0) memcpy(res->data + a->len, b->data, b->len);
    vm_pop_roots(vm, 2);
    *out = val_with_taint(val_obj(res), taint);
    return true;
}

static bool bi_bytes_xor(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_BYTES(argv[0]) || !IS_BYTES(argv[1])) {
        return vm_error(vm, "bytes_xor(a, b) expects 2 bytes buffers");
    }
    PbBytes *a = AS_BYTES(argv[0]);
    PbBytes *b = AS_BYTES(argv[1]);
    if (a->len != b->len) {
        return vm_error(vm, "bytes_xor(): length mismatch (%zu vs %zu)", a->len, b->len);
    }
    uint8_t taint = argv[0].taint | argv[1].taint;
    vm_push_root(vm, argv[0]);
    vm_push_root(vm, argv[1]);
    PbBytes *res = pb_bytes_new(vm, a->len, true);
    a = AS_BYTES(argv[0]);
    b = AS_BYTES(argv[1]);
    size_t n = a->len, i = 0;
    const uint8_t *pa = a->data, *pb = b->data;
    uint8_t *po = res->data;
    for (; i + 4 <= n; i += 4) {
        po[i]     = pa[i]     ^ pb[i];
        po[i + 1] = pa[i + 1] ^ pb[i + 1];
        po[i + 2] = pa[i + 2] ^ pb[i + 2];
        po[i + 3] = pa[i + 3] ^ pb[i + 3];
    }
    for (; i < n; i++) po[i] = pa[i] ^ pb[i];
    vm_pop_roots(vm, 2);
    *out = val_with_taint(val_obj(res), taint);
    return true;
}

static bool bi_bytes_fill(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_NUM(argv[0]) || !IS_NUM(argv[1])) {
        return vm_error(vm, "bytes_fill(n, byte_val) expects (number, number)");
    }
    int64_t n = (int64_t)argv[0].as.num;
    if (n < 0 || (uint64_t)n > (uint64_t)536870912u) {
        return vm_error(vm, "bytes_fill(): length %lld out of range", (long long)n);
    }
    uint8_t bv = (uint8_t)(((int64_t)argv[1].as.num) & 0xFF);
    PbBytes *res = pb_bytes_new(vm, (size_t)n, true);
    if (n > 0) memset(res->data, (int)bv, (size_t)n);
    *out = val_obj(res);
    return true;
}

static bool bi_bytes_index_of(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_BYTES(argv[0])) {
        return vm_error(vm, "bytes_index_of(hay, needle) expects (bytes, bytes|string|byte)");
    }
    PbBytes *hay = AS_BYTES(argv[0]);
    const uint8_t *nd = NULL;
    size_t nlen = 0;
    uint8_t single_b = 0;
    if (IS_BYTES(argv[1])) {
        nd = AS_BYTES(argv[1])->data;
        nlen = AS_BYTES(argv[1])->len;
    } else if (IS_STR(argv[1])) {
        nd = (const uint8_t *)AS_STR(argv[1])->chars;
        nlen = AS_STR(argv[1])->len;
    } else if (IS_NUM(argv[1])) {
        single_b = (uint8_t)(((int64_t)argv[1].as.num) & 0xFF);
        nd = &single_b;
        nlen = 1;
    } else {
        return vm_error(vm, "bytes_index_of(): needle must be bytes, string, or byte number");
    }
    if (nlen == 0) { *out = val_num(0.0); return true; }
    if (nlen <= hay->len) {
        uint8_t first = nd[0];
        for (size_t i = 0; i + nlen <= hay->len; i++) {
            if (hay->data[i] == first && (nlen == 1 || memcmp(hay->data + i, nd, nlen) == 0)) {
                *out = val_num((double)i);
                return true;
            }
        }
    }
    *out = val_num(-1.0);
    return true;
}

static bool bi_bytes_to_array(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1 || !IS_BYTES(argv[0])) {
        return vm_error(vm, "bytes_to_array(b) expects 1 bytes buffer");
    }
    uint8_t taint = argv[0].taint;
    vm_push_root(vm, argv[0]);
    PbBytes *b = AS_BYTES(argv[0]);
    PbArray *arr = pb_array_new(vm, b->len);
    vm_push_root(vm, val_obj(arr));
    b = AS_BYTES(argv[0]);
    for (size_t i = 0; i < b->len; i++) {
        PbValue v = val_num((double)b->data[i]);
        v.taint = taint;
        pb_array_push(vm, arr, v);
    }
    vm_pop_roots(vm, 2);
    *out = val_with_taint(val_obj(arr), taint);
    return true;
}

/* ---- Expanded Zero-Copy `f64buf_*` Vector & Matrix Kernels (v5.8.0) ---- */

static bool bi_f64buf_from_array(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1) return vm_error(vm, "f64buf_from_array(arr) expects 1 array");
    if (IS_F64BUF(argv[0])) {
        vm_push_root(vm, argv[0]);
        PbF64Buf *src = AS_F64BUF(argv[0]);
        PbF64Buf *dst = pb_f64buf_new(vm, src->len, true);
        src = AS_F64BUF(argv[0]);
        if (src->len > 0) memcpy(dst->data, src->data, src->len * sizeof(double));
        vm_pop_roots(vm, 1);
        *out = val_obj(dst);
        return true;
    }
    if (!IS_ARRAY(argv[0])) return vm_error(vm, "f64buf_from_array(arr) expects a numeric array");
    vm_push_root(vm, argv[0]);
    PbArray *arr = AS_ARRAY(argv[0]);
    PbF64Buf *dst = pb_f64buf_new(vm, arr->len, true);
    arr = AS_ARRAY(argv[0]);
    for (size_t i = 0; i < arr->len; i++) {
        if (!IS_NUM(arr->items[i])) {
            vm_pop_roots(vm, 1);
            return vm_error(vm, "f64buf_from_array(): element %zu is not a number", i);
        }
        dst->data[i] = arr->items[i].as.num;
    }
    vm_pop_roots(vm, 1);
    *out = val_obj(dst);
    return true;
}

static bool bi_f64buf_to_array(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1 || !IS_F64BUF(argv[0])) {
        return vm_error(vm, "f64buf_to_array(buf) expects 1 f64buf");
    }
    vm_push_root(vm, argv[0]);
    PbF64Buf *b = AS_F64BUF(argv[0]);
    PbArray *arr = pb_array_new(vm, b->len);
    vm_push_root(vm, val_obj(arr));
    b = AS_F64BUF(argv[0]);
    for (size_t i = 0; i < b->len; i++) {
        pb_array_push(vm, arr, val_num(b->data[i]));
    }
    vm_pop_roots(vm, 2);
    *out = val_obj(arr);
    return true;
}

#if ZR_BUF_X86_64_AVX2
static __attribute__((target("avx2,fma"))) void zr_f64_binop_avx2(const double *pa, const double *pb, double *po, size_t n, int op_kind) {
    size_t i = 0;
    if (op_kind == 0) {
        for (; i + 8u <= n; i += 8u) {
            _mm256_storeu_pd(po + i,      _mm256_add_pd(_mm256_loadu_pd(pa + i),      _mm256_loadu_pd(pb + i)));
            _mm256_storeu_pd(po + i + 4u, _mm256_add_pd(_mm256_loadu_pd(pa + i + 4u), _mm256_loadu_pd(pb + i + 4u)));
        }
        for (; i + 4u <= n; i += 4u) _mm256_storeu_pd(po + i, _mm256_add_pd(_mm256_loadu_pd(pa + i), _mm256_loadu_pd(pb + i)));
        for (; i < n; i++) po[i] = pa[i] + pb[i];
    } else if (op_kind == 1) {
        for (; i + 8u <= n; i += 8u) {
            _mm256_storeu_pd(po + i,      _mm256_sub_pd(_mm256_loadu_pd(pa + i),      _mm256_loadu_pd(pb + i)));
            _mm256_storeu_pd(po + i + 4u, _mm256_sub_pd(_mm256_loadu_pd(pa + i + 4u), _mm256_loadu_pd(pb + i + 4u)));
        }
        for (; i + 4u <= n; i += 4u) _mm256_storeu_pd(po + i, _mm256_sub_pd(_mm256_loadu_pd(pa + i), _mm256_loadu_pd(pb + i)));
        for (; i < n; i++) po[i] = pa[i] - pb[i];
    } else {
        for (; i + 8u <= n; i += 8u) {
            _mm256_storeu_pd(po + i,      _mm256_mul_pd(_mm256_loadu_pd(pa + i),      _mm256_loadu_pd(pb + i)));
            _mm256_storeu_pd(po + i + 4u, _mm256_mul_pd(_mm256_loadu_pd(pa + i + 4u), _mm256_loadu_pd(pb + i + 4u)));
        }
        for (; i + 4u <= n; i += 4u) _mm256_storeu_pd(po + i, _mm256_mul_pd(_mm256_loadu_pd(pa + i), _mm256_loadu_pd(pb + i)));
        for (; i < n; i++) po[i] = pa[i] * pb[i];
    }
}

static __attribute__((target("avx2,fma"))) void zr_f64_scale_avx2(const double *pa, double s, double *po, size_t n) {
    __m256d vs = _mm256_set1_pd(s);
    size_t i = 0;
    for (; i + 8u <= n; i += 8u) {
        _mm256_storeu_pd(po + i,      _mm256_mul_pd(_mm256_loadu_pd(pa + i),      vs));
        _mm256_storeu_pd(po + i + 4u, _mm256_mul_pd(_mm256_loadu_pd(pa + i + 4u), vs));
    }
    for (; i + 4u <= n; i += 4u) _mm256_storeu_pd(po + i, _mm256_mul_pd(_mm256_loadu_pd(pa + i), vs));
    for (; i < n; i++) po[i] = pa[i] * s;
}

static __attribute__((target("avx2,fma"))) void zr_f64_axpy_avx2(const double *pa, const double *pb, double alpha, double *po, size_t n) {
    __m256d va = _mm256_set1_pd(alpha);
    size_t i = 0;
    for (; i + 8u <= n; i += 8u) {
        _mm256_storeu_pd(po + i,      _mm256_fmadd_pd(va, _mm256_loadu_pd(pb + i),      _mm256_loadu_pd(pa + i)));
        _mm256_storeu_pd(po + i + 4u, _mm256_fmadd_pd(va, _mm256_loadu_pd(pb + i + 4u), _mm256_loadu_pd(pa + i + 4u)));
    }
    for (; i + 4u <= n; i += 4u) {
        _mm256_storeu_pd(po + i, _mm256_fmadd_pd(va, _mm256_loadu_pd(pb + i), _mm256_loadu_pd(pa + i)));
    }
    for (; i < n; i++) po[i] = pa[i] + alpha * pb[i];
}
#endif

static bool zr_f64buf_binop(PbVM *vm, int argc, PbValue *argv, int op_kind, const char *fn_name, PbValue *out) {
    if (argc != 2 || !IS_F64BUF(argv[0]) || !IS_F64BUF(argv[1])) {
        return vm_error(vm, "%s(a, b) expects 2 f64bufs", fn_name);
    }
    PbF64Buf *a = AS_F64BUF(argv[0]);
    PbF64Buf *b = AS_F64BUF(argv[1]);
    if (a->len != b->len) {
        return vm_error(vm, "%s(): length mismatch (%zu vs %zu)", fn_name, a->len, b->len);
    }
    vm_push_root(vm, argv[0]);
    vm_push_root(vm, argv[1]);
    PbF64Buf *res = pb_f64buf_new_uninit(vm, a->len, true);
    a = AS_F64BUF(argv[0]);
    b = AS_F64BUF(argv[1]);
    const double *pa = a->data, *pb = b->data;
    double *po = res->data;
    size_t n = a->len;
#if ZR_BUF_X86_64_AVX2
    if (n >= 8u && zr_cpu_simd_level(NULL) >= ZR_SIMD_AVX2) {
        zr_f64_binop_avx2(pa, pb, po, n, op_kind);
        vm_pop_roots(vm, 2);
        *out = val_obj(res);
        return true;
    }
#endif
    size_t i = 0;
    if (op_kind == 0) {
        for (; i + 4 <= n; i += 4) {
            po[i]     = pa[i]     + pb[i];
            po[i + 1] = pa[i + 1] + pb[i + 1];
            po[i + 2] = pa[i + 2] + pb[i + 2];
            po[i + 3] = pa[i + 3] + pb[i + 3];
        }
        for (; i < n; i++) po[i] = pa[i] + pb[i];
    } else if (op_kind == 1) {
        for (; i + 4 <= n; i += 4) {
            po[i]     = pa[i]     - pb[i];
            po[i + 1] = pa[i + 1] - pb[i + 1];
            po[i + 2] = pa[i + 2] - pb[i + 2];
            po[i + 3] = pa[i + 3] - pb[i + 3];
        }
        for (; i < n; i++) po[i] = pa[i] - pb[i];
    } else {
        for (; i + 4 <= n; i += 4) {
            po[i]     = pa[i]     * pb[i];
            po[i + 1] = pa[i + 1] * pb[i + 1];
            po[i + 2] = pa[i + 2] * pb[i + 2];
            po[i + 3] = pa[i + 3] * pb[i + 3];
        }
        for (; i < n; i++) po[i] = pa[i] * pb[i];
    }
    vm_pop_roots(vm, 2);
    *out = val_obj(res);
    return true;
}

static bool bi_f64buf_add(PbVM *vm, int argc, PbValue *argv, PbValue *out) { return zr_f64buf_binop(vm, argc, argv, 0, "f64buf_add", out); }
static bool bi_f64buf_sub(PbVM *vm, int argc, PbValue *argv, PbValue *out) { return zr_f64buf_binop(vm, argc, argv, 1, "f64buf_sub", out); }
static bool bi_f64buf_mul(PbVM *vm, int argc, PbValue *argv, PbValue *out) { return zr_f64buf_binop(vm, argc, argv, 2, "f64buf_mul", out); }

static bool bi_f64buf_scale(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_F64BUF(argv[0]) || !IS_NUM(argv[1])) {
        return vm_error(vm, "f64buf_scale(a, s) expects (f64buf, number)");
    }
    double s = argv[1].as.num;
    vm_push_root(vm, argv[0]);
    PbF64Buf *a = AS_F64BUF(argv[0]);
    PbF64Buf *res = pb_f64buf_new_uninit(vm, a->len, true);
    a = AS_F64BUF(argv[0]);
    const double *pa = a->data;
    double *po = res->data;
    size_t n = a->len;
#if ZR_BUF_X86_64_AVX2
    if (n >= 8u && zr_cpu_simd_level(NULL) >= ZR_SIMD_AVX2) {
        zr_f64_scale_avx2(pa, s, po, n);
        vm_pop_roots(vm, 1);
        *out = val_obj(res);
        return true;
    }
#endif
    size_t i = 0;
    for (; i + 4 <= n; i += 4) {
        po[i]     = pa[i]     * s;
        po[i + 1] = pa[i + 1] * s;
        po[i + 2] = pa[i + 2] * s;
        po[i + 3] = pa[i + 3] * s;
    }
    for (; i < n; i++) po[i] = pa[i] * s;
    vm_pop_roots(vm, 1);
    *out = val_obj(res);
    return true;
}

static bool bi_f64buf_axpy(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 3 || !IS_F64BUF(argv[0]) || !IS_F64BUF(argv[1]) || !IS_NUM(argv[2])) {
        return vm_error(vm, "f64buf_axpy(a, b, alpha) expects (f64buf, f64buf, number)");
    }
    PbF64Buf *a = AS_F64BUF(argv[0]);
    PbF64Buf *b = AS_F64BUF(argv[1]);
    if (a->len != b->len) {
        return vm_error(vm, "f64buf_axpy(): length mismatch (%zu vs %zu)", a->len, b->len);
    }
    double alpha = argv[2].as.num;
    vm_push_root(vm, argv[0]);
    vm_push_root(vm, argv[1]);
    PbF64Buf *res = pb_f64buf_new_uninit(vm, a->len, true);
    a = AS_F64BUF(argv[0]);
    b = AS_F64BUF(argv[1]);
    const double *pa = a->data, *pb = b->data;
    double *po = res->data;
    size_t n = a->len;
#if ZR_BUF_X86_64_AVX2
    if (n >= 8u && zr_cpu_simd_level(NULL) >= ZR_SIMD_AVX2) {
        zr_f64_axpy_avx2(pa, pb, alpha, po, n);
        vm_pop_roots(vm, 2);
        *out = val_obj(res);
        return true;
    }
#endif
    size_t i = 0;
    for (; i + 4 <= n; i += 4) {
        po[i]     = pa[i]     + alpha * pb[i];
        po[i + 1] = pa[i + 1] + alpha * pb[i + 1];
        po[i + 2] = pa[i + 2] + alpha * pb[i + 2];
        po[i + 3] = pa[i + 3] + alpha * pb[i + 3];
    }
    for (; i < n; i++) po[i] = pa[i] + alpha * pb[i];
    vm_pop_roots(vm, 2);
    *out = val_obj(res);
    return true;
}

static bool bi_f64buf_norm(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1 || !IS_F64BUF(argv[0])) {
        return vm_error(vm, "f64buf_norm(a) expects 1 f64buf");
    }
    PbF64Buf *a = AS_F64BUF(argv[0]);
    const double *p = a->data;
    size_t n = a->len, i = 0;
    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
    for (; i + 4 <= n; i += 4) {
        s0 += p[i]     * p[i];
        s1 += p[i + 1] * p[i + 1];
        s2 += p[i + 2] * p[i + 2];
        s3 += p[i + 3] * p[i + 3];
    }
    double tot = (s0 + s1) + (s2 + s3);
    for (; i < n; i++) tot += p[i] * p[i];
    *out = val_num(sqrt(tot));
    return true;
}

static bool bi_f64buf_cosine(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_F64BUF(argv[0]) || !IS_F64BUF(argv[1])) {
        return vm_error(vm, "f64buf_cosine(a, b) expects 2 f64bufs");
    }
    PbF64Buf *a = AS_F64BUF(argv[0]);
    PbF64Buf *b = AS_F64BUF(argv[1]);
    if (a->len != b->len) {
        return vm_error(vm, "f64buf_cosine(): length mismatch (%zu vs %zu)", a->len, b->len);
    }
    const double *pa = a->data, *pb = b->data;
    double dot = 0.0, na = 0.0, nb = 0.0;
    for (size_t i = 0; i < a->len; i++) {
        double va = pa[i], vb = pb[i];
        dot += va * vb;
        na += va * va;
        nb += vb * vb;
    }
    double denom = sqrt(na) * sqrt(nb);
    *out = val_num(denom > 0.0 ? (dot / denom) : 0.0);
    return true;
}

static bool bi_f64buf_softmax(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1 || !IS_F64BUF(argv[0])) {
        return vm_error(vm, "f64buf_softmax(a) expects 1 f64buf");
    }
    vm_push_root(vm, argv[0]);
    PbF64Buf *a = AS_F64BUF(argv[0]);
    size_t n = a->len;
    PbF64Buf *res = pb_f64buf_new(vm, n, true);
    a = AS_F64BUF(argv[0]);
    if (n > 0) {
        const double *pa = a->data;
        double *po = res->data;
        double mx = pa[0];
        for (size_t i = 1; i < n; i++) {
            if (pa[i] > mx) mx = pa[i];
        }
        double sum = 0.0;
        for (size_t i = 0; i < n; i++) {
            double e = exp(pa[i] - mx);
            po[i] = e;
            sum += e;
        }
        if (sum > 0.0) {
            double inv = 1.0 / sum;
            for (size_t i = 0; i < n; i++) po[i] *= inv;
        }
    }
    vm_pop_roots(vm, 1);
    *out = val_obj(res);
    return true;
}

static bool bi_f64buf_rms_norm(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc < 1 || argc > 2 || !IS_F64BUF(argv[0]) || (argc == 2 && !IS_NUM(argv[1]))) {
        return vm_error(vm, "f64buf_rms_norm(a[, eps]) expects (f64buf[, number])");
    }
    double eps = (argc == 2) ? argv[1].as.num : 1e-6;
    if (eps < 0.0) eps = 1e-6;
    vm_push_root(vm, argv[0]);
    PbF64Buf *a = AS_F64BUF(argv[0]);
    size_t n = a->len;
    PbF64Buf *res = pb_f64buf_new(vm, n, true);
    a = AS_F64BUF(argv[0]);
    if (n > 0) {
        const double *pa = a->data;
        double *po = res->data;
        double sq = 0.0;
        for (size_t i = 0; i < n; i++) sq += pa[i] * pa[i];
        double inv_rms = 1.0 / sqrt((sq / (double)n) + eps);
        for (size_t i = 0; i < n; i++) po[i] = pa[i] * inv_rms;
    }
    vm_pop_roots(vm, 1);
    *out = val_obj(res);
    return true;
}

static bool bi_f64buf_argmax(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1 || !IS_F64BUF(argv[0])) {
        return vm_error(vm, "f64buf_argmax(a) expects 1 f64buf");
    }
    PbF64Buf *a = AS_F64BUF(argv[0]);
    if (a->len == 0) { *out = val_num(-1.0); return true; }
    size_t best_i = 0;
    double best_v = a->data[0];
    for (size_t i = 1; i < a->len; i++) {
        if (a->data[i] > best_v) {
            best_v = a->data[i];
            best_i = i;
        }
    }
    *out = val_num((double)best_i);
    return true;
}

#if ZR_BUF_X86_64_AVX2
__attribute__((target("avx2,fma")))
static inline double zr_matvec_hsum256_pd(__m256d v) {
    __m128d lo = _mm256_castpd256_pd128(v);
    __m128d hi = _mm256_extractf128_pd(v, 1);
    lo = _mm_add_pd(lo, hi);
    __m128d hi64 = _mm_unpackhi_pd(lo, lo);
    return _mm_cvtsd_f64(_mm_add_sd(lo, hi64));
}

__attribute__((target("avx2,fma")))
static void zr_matvec_rows_avx2_fma(const double *pm, const double *px, double *po,
                                    size_t r0, size_t r1, size_t cols) {
    size_t r = r0;
    for (; r + 4 <= r1; r += 4) {
        const double *p0 = pm + (r + 0) * cols;
        const double *p1 = pm + (r + 1) * cols;
        const double *p2 = pm + (r + 2) * cols;
        const double *p3 = pm + (r + 3) * cols;
        __m256d a0 = _mm256_setzero_pd(), b0 = _mm256_setzero_pd();
        __m256d a1 = _mm256_setzero_pd(), b1 = _mm256_setzero_pd();
        __m256d a2 = _mm256_setzero_pd(), b2 = _mm256_setzero_pd();
        __m256d a3 = _mm256_setzero_pd(), b3 = _mm256_setzero_pd();
        size_t c = 0;
        for (; c + 8 <= cols; c += 8) {
            __m256d xv0 = _mm256_loadu_pd(px + c);
            __m256d xv1 = _mm256_loadu_pd(px + c + 4);
            a0 = _mm256_fmadd_pd(_mm256_loadu_pd(p0 + c),     xv0, a0);
            b0 = _mm256_fmadd_pd(_mm256_loadu_pd(p0 + c + 4), xv1, b0);
            a1 = _mm256_fmadd_pd(_mm256_loadu_pd(p1 + c),     xv0, a1);
            b1 = _mm256_fmadd_pd(_mm256_loadu_pd(p1 + c + 4), xv1, b1);
            a2 = _mm256_fmadd_pd(_mm256_loadu_pd(p2 + c),     xv0, a2);
            b2 = _mm256_fmadd_pd(_mm256_loadu_pd(p2 + c + 4), xv1, b2);
            a3 = _mm256_fmadd_pd(_mm256_loadu_pd(p3 + c),     xv0, a3);
            b3 = _mm256_fmadd_pd(_mm256_loadu_pd(p3 + c + 4), xv1, b3);
        }
        if (c + 4 <= cols) {
            __m256d xv0 = _mm256_loadu_pd(px + c);
            a0 = _mm256_fmadd_pd(_mm256_loadu_pd(p0 + c), xv0, a0);
            a1 = _mm256_fmadd_pd(_mm256_loadu_pd(p1 + c), xv0, a1);
            a2 = _mm256_fmadd_pd(_mm256_loadu_pd(p2 + c), xv0, a2);
            a3 = _mm256_fmadd_pd(_mm256_loadu_pd(p3 + c), xv0, a3);
            c += 4;
        }
        double s0 = zr_matvec_hsum256_pd(_mm256_add_pd(a0, b0));
        double s1 = zr_matvec_hsum256_pd(_mm256_add_pd(a1, b1));
        double s2 = zr_matvec_hsum256_pd(_mm256_add_pd(a2, b2));
        double s3 = zr_matvec_hsum256_pd(_mm256_add_pd(a3, b3));
        for (; c < cols; c++) {
            double xv = px[c];
            s0 += p0[c] * xv;
            s1 += p1[c] * xv;
            s2 += p2[c] * xv;
            s3 += p3[c] * xv;
        }
        po[r + 0] = s0;
        po[r + 1] = s1;
        po[r + 2] = s2;
        po[r + 3] = s3;
    }
    for (; r < r1; r++) {
        const double *rowp = pm + r * cols;
        __m256d a0 = _mm256_setzero_pd(), b0 = _mm256_setzero_pd();
        size_t c = 0;
        for (; c + 8 <= cols; c += 8) {
            a0 = _mm256_fmadd_pd(_mm256_loadu_pd(rowp + c),     _mm256_loadu_pd(px + c),     a0);
            b0 = _mm256_fmadd_pd(_mm256_loadu_pd(rowp + c + 4), _mm256_loadu_pd(px + c + 4), b0);
        }
        if (c + 4 <= cols) {
            a0 = _mm256_fmadd_pd(_mm256_loadu_pd(rowp + c), _mm256_loadu_pd(px + c), a0);
            c += 4;
        }
        double acc = zr_matvec_hsum256_pd(_mm256_add_pd(a0, b0));
        for (; c < cols; c++) acc += rowp[c] * px[c];
        po[r] = acc;
    }
}
#endif

static void zr_matvec_rows_scalar(const double *pm, const double *px, double *po,
                                  size_t r0, size_t r1, size_t cols) {
    for (size_t r = r0; r < r1; r++) {
        const double *rowp = pm + r * cols;
        size_t c = 0;
        double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
        for (; c + 4 <= cols; c += 4) {
            s0 += rowp[c]     * px[c];
            s1 += rowp[c + 1] * px[c + 1];
            s2 += rowp[c + 2] * px[c + 2];
            s3 += rowp[c + 3] * px[c + 3];
        }
        double acc = (s0 + s1) + (s2 + s3);
        for (; c < cols; c++) acc += rowp[c] * px[c];
        po[r] = acc;
    }
}

static inline bool zr_matvec_use_avx2_fma(void) {
#if ZR_BUF_X86_64_AVX2
    return zr_cpu_simd_level(NULL) >= ZR_SIMD_AVX2;
#else
    return false;
#endif
}

typedef struct {
    const double *pm;
    const double *px;
    double       *po;
    size_t        rows;
    size_t        cols;
    bool          use_avx2;
} ZrMatVecCtx;

static void zr_f64buf_matvec_worker(int tid, int nthreads, void *raw) {
    ZrMatVecCtx *m = (ZrMatVecCtx *)raw;
    size_t r0 = ((size_t)tid * m->rows) / (size_t)nthreads;
    size_t r1 = ((size_t)(tid + 1) * m->rows) / (size_t)nthreads;
    if (r0 >= r1) return;
#if ZR_BUF_X86_64_AVX2
    if (m->use_avx2) {
        zr_matvec_rows_avx2_fma(m->pm, m->px, m->po, r0, r1, m->cols);
        return;
    }
#endif
    zr_matvec_rows_scalar(m->pm, m->px, m->po, r0, r1, m->cols);
}

static bool bi_f64buf_matvec(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 4 || !IS_F64BUF(argv[0]) || !IS_NUM(argv[1]) || !IS_NUM(argv[2]) || !IS_F64BUF(argv[3])) {
        return vm_error(vm, "f64buf_matvec(mat_buf, rows, cols, x_buf) expects (f64buf, number, number, f64buf)");
    }
    int64_t r64 = (int64_t)argv[1].as.num;
    int64_t c64 = (int64_t)argv[2].as.num;
    if (r64 < 0 || c64 < 0) return vm_error(vm, "f64buf_matvec(): rows and cols must be non-negative");
    size_t rows = (size_t)r64, cols = (size_t)c64;
    PbF64Buf *mat = AS_F64BUF(argv[0]);
    PbF64Buf *x = AS_F64BUF(argv[3]);
    if (cols > 0 && rows > SIZE_MAX / cols) return vm_error(vm, "f64buf_matvec(): dimensions overflow");
    if (mat->len < rows * cols) {
        return vm_error(vm, "f64buf_matvec(): matrix buffer too small (%zu < %zu)", mat->len, rows * cols);
    }
    if (x->len != cols) {
        return vm_error(vm, "f64buf_matvec(): vector length mismatch (%zu != %zu)", x->len, cols);
    }
    vm_push_root(vm, argv[0]);
    vm_push_root(vm, argv[3]);
    PbF64Buf *res = pb_f64buf_new_uninit(vm, rows, true);
    mat = AS_F64BUF(argv[0]);
    x = AS_F64BUF(argv[3]);
    const double *pm = mat->data;
    const double *px = x->data;
    double *po = res->data;
    bool use_avx2 = zr_matvec_use_avx2_fma();
    if (rows >= 32 && rows * cols >= 65536) {
        ZrMatVecCtx mctx = { pm, px, po, rows, cols, use_avx2 };
        (void)zr_hpc_parallel_exec(0, zr_f64buf_matvec_worker, &mctx);
    } else {
#if ZR_BUF_X86_64_AVX2
        if (use_avx2) {
            zr_matvec_rows_avx2_fma(pm, px, po, 0, rows, cols);
        } else
#endif
        {
            zr_matvec_rows_scalar(pm, px, po, 0, rows, cols);
        }
    }
    vm_pop_roots(vm, 2);
    *out = val_obj(res);
    return true;
}

/* ---- Native BitNet b1.58 Zero-Multiply Ternary Kernels (v5.8.0) ---- */

static bool bi_bitnet_pack_ternary(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 3 && argc != 1) {
        return vm_error(vm, "bitnet_pack_ternary(weights, rows, cols) expects (array|f64buf, rows, cols)");
    }
    size_t rows = 0, cols = 0;
    bool is_2d = false;
    if (argc == 1) {
        if (!IS_ARRAY(argv[0])) {
            return vm_error(vm, "bitnet_pack_ternary(weights_2d) with 1 arg expects a 2D array");
        }
        PbArray *outer = AS_ARRAY(argv[0]);
        rows = outer->len;
        if (rows > 0) {
            if (!IS_ARRAY(outer->items[0])) {
                return vm_error(vm, "bitnet_pack_ternary(weights_2d): row 0 is not an array");
            }
            cols = AS_ARRAY(outer->items[0])->len;
            is_2d = true;
        }
    } else {
        if (!IS_NUM(argv[1]) || !IS_NUM(argv[2])) {
            return vm_error(vm, "bitnet_pack_ternary(weights, rows, cols): rows and cols must be numbers");
        }
        int64_t r64 = (int64_t)argv[1].as.num;
        int64_t c64 = (int64_t)argv[2].as.num;
        if (r64 < 0 || c64 < 0) return vm_error(vm, "bitnet_pack_ternary(): rows and cols must be non-negative");
        rows = (size_t)r64;
        cols = (size_t)c64;
        if (IS_ARRAY(argv[0]) && AS_ARRAY(argv[0])->len > 0 && IS_ARRAY(AS_ARRAY(argv[0])->items[0])) {
            is_2d = true;
        }
    }
    if (cols > 0 && rows > (size_t)67108864u / cols) {
        return vm_error(vm, "bitnet_pack_ternary(): matrix dimensions too large");
    }
    size_t total = rows * cols;
    double *flat = NULL;
    bool free_flat = false;
    if (IS_F64BUF(argv[0])) {
        PbF64Buf *fb = AS_F64BUF(argv[0]);
        if (fb->len < total) {
            return vm_error(vm, "bitnet_pack_ternary(): f64buf length %zu < %zu", fb->len, total);
        }
        flat = fb->data;
    } else if (IS_ARRAY(argv[0])) {
        PbArray *arr = AS_ARRAY(argv[0]);
        if (total > 0) {
            flat = (double *)zr_xmalloc(total * sizeof(double));
            free_flat = true;
            if (is_2d) {
                if (arr->len != rows) {
                    free(flat);
                    return vm_error(vm, "bitnet_pack_ternary(): row count mismatch (%zu != %zu)", arr->len, rows);
                }
                for (size_t r = 0; r < rows; r++) {
                    if (!IS_ARRAY(arr->items[r]) || AS_ARRAY(arr->items[r])->len != cols) {
                        free(flat);
                        return vm_error(vm, "bitnet_pack_ternary(): row %zu length mismatch", r);
                    }
                    PbArray *row = AS_ARRAY(arr->items[r]);
                    for (size_t c = 0; c < cols; c++) {
                        if (!IS_NUM(row->items[c])) {
                            free(flat);
                            return vm_error(vm, "bitnet_pack_ternary(): weight[%zu][%zu] is not numeric", r, c);
                        }
                        flat[r * cols + c] = row->items[c].as.num;
                    }
                }
            } else {
                if (arr->len < total) {
                    free(flat);
                    return vm_error(vm, "bitnet_pack_ternary(): flat array length %zu < %zu", arr->len, total);
                }
                for (size_t i = 0; i < total; i++) {
                    if (!IS_NUM(arr->items[i])) {
                        free(flat);
                        return vm_error(vm, "bitnet_pack_ternary(): element %zu is not numeric", i);
                    }
                    flat[i] = arr->items[i].as.num;
                }
            }
        }
    } else {
        return vm_error(vm, "bitnet_pack_ternary(): weights must be a 2D array, flat array, or f64buf");
    }

    double sum_abs = 0.0;
    for (size_t i = 0; i < total; i++) sum_abs += fabs(flat[i]);
    double gamma = (total > 0) ? (sum_abs / (double)total) : 0.0;

    size_t packed_len = (total + 3u) / 4u;
    vm_push_root(vm, argv[0]);
    PbBytes *packed = pb_bytes_new(vm, packed_len, true);
    vm_push_root(vm, val_obj(packed));
    if (!free_flat && IS_F64BUF(argv[0])) flat = AS_F64BUF(argv[0])->data;

    uint64_t nnz = 0;
    if (gamma > 1e-12 && total > 0) {
        double inv_gamma = 1.0 / (gamma + 1e-12);
        uint8_t *dst = packed->data;
        for (size_t i = 0; i < total; i++) {
            double sc = flat[i] * inv_gamma;
            uint8_t code = 0u;
            if (sc >= 0.5) { code = 1u; nnz++; }
            else if (sc <= -0.5) { code = 2u; nnz++; }
            if (code != 0u) {
                dst[i >> 2] |= (uint8_t)(code << ((i & 3u) * 2u));
            }
        }
    }
    if (free_flat) free(flat);

    double sparsity = (total > 0) ? (1.0 - ((double)nnz / (double)total)) : 0.0;
    PbMap *res = pb_map_new_raw(vm, 8);
    vm_push_root(vm, val_obj(res));
    pb_map_set_cstr(vm, res, "rows", val_num((double)rows));
    pb_map_set_cstr(vm, res, "cols", val_num((double)cols));
    pb_map_set_cstr(vm, res, "gamma", val_num(gamma));
    pb_map_set_cstr(vm, res, "packed", val_obj(packed));
    pb_map_set_cstr(vm, res, "nnz", val_num((double)nnz));
    pb_map_set_cstr(vm, res, "sparsity", val_num(sparsity));
    vm_pop_roots(vm, 3);
    *out = val_obj(res);
    return true;
}

static double  zr_bitnet_lut[256][4];
static uint8_t zr_bitnet_pop_pos[256];
static uint8_t zr_bitnet_pop_neg[256];
static bool    zr_bitnet_lut_ready = false;

static void zr_bitnet_init_lut(void) {
    if (ZR_LIKELY(zr_bitnet_lut_ready)) return;
    for (int b = 0; b < 256; b++) {
        uint8_t pos = 0, neg = 0;
        for (int k = 0; k < 4; k++) {
            uint8_t t = (uint8_t)((b >> (k * 2)) & 3);
            if (t == 1u) { zr_bitnet_lut[b][k] = 1.0; pos++; }
            else if (t == 2u) { zr_bitnet_lut[b][k] = -1.0; neg++; }
            else { zr_bitnet_lut[b][k] = 0.0; }
        }
        zr_bitnet_pop_pos[b] = pos;
        zr_bitnet_pop_neg[b] = neg;
    }
    zr_bitnet_lut_ready = true;
}

static void zr_bitnet_rows_scalar(const uint8_t *pbytes, const double *x_ptr, double *y_buf,
                                  size_t r0, size_t r1, size_t cols, double gamma,
                                  uint64_t *out_adds, uint64_t *out_subs) {
    uint64_t adds = 0, subs = 0;
    for (size_t r = r0; r < r1; r++) {
        double acc = 0.0;
        size_t base = r * cols;
        size_t c = 0;
        while (c < cols && ((base + c) & 3u) != 0u) {
            size_t idx = base + c;
            uint8_t code = (pbytes[idx >> 2] >> ((idx & 3u) * 2u)) & 3u;
            if (code == 1u) { acc += x_ptr[c]; adds++; }
            else if (code == 2u) { acc -= x_ptr[c]; subs++; }
            c++;
        }
        while (c + 4u <= cols) {
            uint8_t byte = pbytes[(base + c) >> 2];
            const double *w = zr_bitnet_lut[byte];
            acc += w[0] * x_ptr[c] + w[1] * x_ptr[c + 1] + w[2] * x_ptr[c + 2] + w[3] * x_ptr[c + 3];
            adds += zr_bitnet_pop_pos[byte];
            subs += zr_bitnet_pop_neg[byte];
            c += 4u;
        }
        for (; c < cols; c++) {
            size_t idx = base + c;
            uint8_t code = (pbytes[idx >> 2] >> ((idx & 3u) * 2u)) & 3u;
            if (code == 1u) { acc += x_ptr[c]; adds++; }
            else if (code == 2u) { acc -= x_ptr[c]; subs++; }
        }
        y_buf[r] = acc * gamma;
    }
    *out_adds = adds;
    *out_subs = subs;
}

#if ZR_BUF_X86_64_AVX2
static inline __attribute__((target("avx2,fma"))) double zr_bitnet_hsum256(__m256d v) {
    __m128d lo = _mm256_castpd256_pd128(v);
    __m128d hi = _mm256_extractf128_pd(v, 1);
    __m128d s2 = _mm_add_pd(lo, hi);
    return _mm_cvtsd_f64(_mm_add_sd(s2, _mm_unpackhi_pd(s2, s2)));
}

static __attribute__((target("avx2,fma"))) void zr_bitnet_rows_avx2_fma(
    const uint8_t *pbytes, const double *x_ptr, double *y_buf,
    size_t r0, size_t r1, size_t cols, double gamma,
    uint64_t *out_adds, uint64_t *out_subs) {
    uint64_t adds = 0, subs = 0;
    size_t r = r0;
    if ((cols & 3u) == 0u) {
        size_t cbytes = cols >> 2;
        for (; r + 4u <= r1; r += 4u) {
            const uint8_t *p0 = pbytes + (r + 0u) * cbytes;
            const uint8_t *p1 = pbytes + (r + 1u) * cbytes;
            const uint8_t *p2 = pbytes + (r + 2u) * cbytes;
            const uint8_t *p3 = pbytes + (r + 3u) * cbytes;
            __m256d a0 = _mm256_setzero_pd();
            __m256d a1 = _mm256_setzero_pd();
            __m256d a2 = _mm256_setzero_pd();
            __m256d a3 = _mm256_setzero_pd();
            for (size_t cb = 0; cb < cbytes; cb++) {
                __m256d vx = _mm256_loadu_pd(x_ptr + (cb << 2));
                uint8_t b0 = p0[cb], b1 = p1[cb], b2 = p2[cb], b3 = p3[cb];
                a0 = _mm256_fmadd_pd(_mm256_loadu_pd(zr_bitnet_lut[b0]), vx, a0);
                a1 = _mm256_fmadd_pd(_mm256_loadu_pd(zr_bitnet_lut[b1]), vx, a1);
                a2 = _mm256_fmadd_pd(_mm256_loadu_pd(zr_bitnet_lut[b2]), vx, a2);
                a3 = _mm256_fmadd_pd(_mm256_loadu_pd(zr_bitnet_lut[b3]), vx, a3);
                adds += (uint64_t)(zr_bitnet_pop_pos[b0] + zr_bitnet_pop_pos[b1] +
                                   zr_bitnet_pop_pos[b2] + zr_bitnet_pop_pos[b3]);
                subs += (uint64_t)(zr_bitnet_pop_neg[b0] + zr_bitnet_pop_neg[b1] +
                                   zr_bitnet_pop_neg[b2] + zr_bitnet_pop_neg[b3]);
            }
            y_buf[r + 0u] = zr_bitnet_hsum256(a0) * gamma;
            y_buf[r + 1u] = zr_bitnet_hsum256(a1) * gamma;
            y_buf[r + 2u] = zr_bitnet_hsum256(a2) * gamma;
            y_buf[r + 3u] = zr_bitnet_hsum256(a3) * gamma;
        }
        for (; r < r1; r++) {
            const uint8_t *pr = pbytes + r * cbytes;
            __m256d acc = _mm256_setzero_pd();
            for (size_t cb = 0; cb < cbytes; cb++) {
                uint8_t b = pr[cb];
                acc = _mm256_fmadd_pd(_mm256_loadu_pd(zr_bitnet_lut[b]), _mm256_loadu_pd(x_ptr + (cb << 2)), acc);
                adds += zr_bitnet_pop_pos[b];
                subs += zr_bitnet_pop_neg[b];
            }
            y_buf[r] = zr_bitnet_hsum256(acc) * gamma;
        }
    } else {
        for (; r < r1; r++) {
            double tail_acc = 0.0;
            size_t base = r * cols;
            size_t c = 0;
            while (c < cols && ((base + c) & 3u) != 0u) {
                size_t idx = base + c;
                uint8_t code = (pbytes[idx >> 2] >> ((idx & 3u) * 2u)) & 3u;
                if (code == 1u) { tail_acc += x_ptr[c]; adds++; }
                else if (code == 2u) { tail_acc -= x_ptr[c]; subs++; }
                c++;
            }
            __m256d acc = _mm256_setzero_pd();
            while (c + 4u <= cols) {
                uint8_t b = pbytes[(base + c) >> 2];
                acc = _mm256_fmadd_pd(_mm256_loadu_pd(zr_bitnet_lut[b]), _mm256_loadu_pd(x_ptr + c), acc);
                adds += zr_bitnet_pop_pos[b];
                subs += zr_bitnet_pop_neg[b];
                c += 4u;
            }
            double total = tail_acc + zr_bitnet_hsum256(acc);
            for (; c < cols; c++) {
                size_t idx = base + c;
                uint8_t code = (pbytes[idx >> 2] >> ((idx & 3u) * 2u)) & 3u;
                if (code == 1u) { total += x_ptr[c]; adds++; }
                else if (code == 2u) { total -= x_ptr[c]; subs++; }
            }
            y_buf[r] = total * gamma;
        }
    }
    *out_adds = adds;
    *out_subs = subs;
}
#endif

typedef struct {
    const uint8_t *pbytes;
    const double  *x_ptr;
    double        *y_buf;
    size_t         rows;
    size_t         cols;
    double         gamma;
    bool           use_avx2;
    uint64_t       t_adds[64];
    uint64_t       t_subs[64];
} ZrBitNetCtx;

static void zr_bitnet_matvec_worker(int tid, int nthreads, void *raw) {
    ZrBitNetCtx *bc = (ZrBitNetCtx *)raw;
    size_t r0 = ((size_t)tid * bc->rows) / (size_t)nthreads;
    size_t r1 = ((size_t)(tid + 1) * bc->rows) / (size_t)nthreads;
    uint64_t adds = 0, subs = 0;
    if (r0 < r1) {
#if ZR_BUF_X86_64_AVX2
        if (bc->use_avx2) {
            zr_bitnet_rows_avx2_fma(bc->pbytes, bc->x_ptr, bc->y_buf, r0, r1, bc->cols, bc->gamma, &adds, &subs);
        } else
#endif
        {
            zr_bitnet_rows_scalar(bc->pbytes, bc->x_ptr, bc->y_buf, r0, r1, bc->cols, bc->gamma, &adds, &subs);
        }
    }
    if (tid >= 0 && tid < 64) {
        bc->t_adds[tid] = adds;
        bc->t_subs[tid] = subs;
    }
}

static bool bi_bitnet_matvec(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 2 || !IS_MAP(argv[0]) || (!IS_ARRAY(argv[1]) && !IS_F64BUF(argv[1]))) {
        return vm_error(vm, "bitnet_matvec(packed_map, x) expects (map, array|f64buf)");
    }
    PbMap *pm = AS_MAP(argv[0]);
    PbValue v_rows = val_nil(), v_cols = val_nil(), v_gamma = val_nil(), v_packed = val_nil();
    if (!pb_map_get_cstr(pm, "rows", &v_rows) || !IS_NUM(v_rows) ||
        !pb_map_get_cstr(pm, "cols", &v_cols) || !IS_NUM(v_cols) ||
        !pb_map_get_cstr(pm, "gamma", &v_gamma) || !IS_NUM(v_gamma) ||
        !pb_map_get_cstr(pm, "packed", &v_packed) || !IS_BYTES(v_packed)) {
        return vm_error(vm, "bitnet_matvec(): invalid packed_map (requires rows, cols, gamma, packed bytes)");
    }
    int64_t r64 = (int64_t)v_rows.as.num;
    int64_t c64 = (int64_t)v_cols.as.num;
    if (r64 < 0 || c64 < 0) return vm_error(vm, "bitnet_matvec(): invalid negative dimensions");
    size_t rows = (size_t)r64, cols = (size_t)c64;
    if (cols > 0 && rows > (SIZE_MAX - 3u) / cols) {
        return vm_error(vm, "bitnet_matvec(): dimensions overflow");
    }
    double gamma = v_gamma.as.num;
    PbBytes *packed_obj = AS_BYTES(v_packed);
    size_t need_bytes = (rows * cols + 3u) / 4u;
    if (packed_obj->len < need_bytes) {
        return vm_error(vm, "bitnet_matvec(): packed bytes too short (%zu < %zu)", packed_obj->len, need_bytes);
    }

    double stack_x[512];
    const double *x_ptr = NULL;
    double *heap_x = NULL;
    if (IS_F64BUF(argv[1])) {
        PbF64Buf *xf = AS_F64BUF(argv[1]);
        if (xf->len != cols) {
            return vm_error(vm, "bitnet_matvec(): input vector length %zu != cols %zu", xf->len, cols);
        }
        x_ptr = xf->data;
    } else {
        PbArray *xa = AS_ARRAY(argv[1]);
        if (xa->len != cols) {
            return vm_error(vm, "bitnet_matvec(): input array length %zu != cols %zu", xa->len, cols);
        }
        double *dst_x = (cols <= 512u) ? stack_x : (heap_x = (double *)zr_xmalloc((cols ? cols : 1u) * sizeof(double)));
        for (size_t i = 0; i < cols; i++) {
            if (!IS_NUM(xa->items[i])) {
                free(heap_x);
                return vm_error(vm, "bitnet_matvec(): x[%zu] is not a number", i);
            }
            dst_x[i] = xa->items[i].as.num;
        }
        x_ptr = dst_x;
    }

    double stack_y[512];
    double *heap_y = NULL;
    double *y_buf = (rows <= 512u) ? stack_y : (heap_y = (double *)zr_xmalloc((rows ? rows : 1u) * sizeof(double)));

    zr_bitnet_init_lut();
    const uint8_t *pbytes = packed_obj->data;
    bool use_avx2 = zr_matvec_use_avx2_fma();
    uint64_t add_ops = 0;
    uint64_t sub_ops = 0;

    if (rows >= 32u && rows * cols >= 65536u) {
        ZrBitNetCtx bctx;
        bctx.pbytes = pbytes;
        bctx.x_ptr = x_ptr;
        bctx.y_buf = y_buf;
        bctx.rows = rows;
        bctx.cols = cols;
        bctx.gamma = gamma;
        bctx.use_avx2 = use_avx2;
        int nthreads = zr_hpc_parallel_exec(0, zr_bitnet_matvec_worker, &bctx);
        if (nthreads > 64) nthreads = 64;
        for (int t = 0; t < nthreads; t++) {
            add_ops += bctx.t_adds[t];
            sub_ops += bctx.t_subs[t];
        }
    } else {
#if ZR_BUF_X86_64_AVX2
        if (use_avx2) {
            zr_bitnet_rows_avx2_fma(pbytes, x_ptr, y_buf, 0, rows, cols, gamma, &add_ops, &sub_ops);
        } else
#endif
        {
            zr_bitnet_rows_scalar(pbytes, x_ptr, y_buf, 0, rows, cols, gamma, &add_ops, &sub_ops);
        }
    }

    free(heap_x);

    PbArray *out_arr = pb_array_new(vm, rows);
    vm_push_root(vm, val_obj(out_arr));
    for (size_t r = 0; r < rows; r++) out_arr->items[r] = val_num(y_buf[r]);
    out_arr->len = rows;
    free(heap_y);

    PbMap *res = pb_map_new_raw(vm, 6);
    vm_push_root(vm, val_obj(res));
    pb_map_set_cstr(vm, res, "out", val_obj(out_arr));
    pb_map_set_cstr(vm, res, "mul_ops", val_num(0.0));
    pb_map_set_cstr(vm, res, "add_ops", val_num((double)add_ops));
    pb_map_set_cstr(vm, res, "sub_ops", val_num((double)sub_ops));
    vm_pop_roots(vm, 2);
    *out = val_obj(res);
    return true;
}

/* ---- Native Quantized 1.58-Bit True mul=0 LUT4/SIMD Dot Product (v6.8.0) ----
 * mode 0 (default, bitnet_pack_ternary): 0 -> 0, 1 -> +1, 2 -> -1, 3 -> 0
 * mode 1 (PBW2BIN1):                     0 -> -1, 1 -> 0, 2 -> +1, 3 -> 0
 * Strictly ZERO floating-point multiplications (mask + add/sub only).
 */
static uint64_t zr_lut4_pos_mask[2][256][4];
static uint64_t zr_lut4_neg_mask[2][256][4];
static int8_t   zr_lut4_trit_val[2][256][4];
static bool     zr_lut4_masks_ready = false;

static void zr_lut4_init_masks(void) {
    if (ZR_LIKELY(zr_lut4_masks_ready)) return;
    for (int b = 0; b < 256; b++) {
        for (int k = 0; k < 4; k++) {
            uint8_t code = (uint8_t)((b >> (k * 2)) & 3);
            /* mode 0: 0->0, 1->+1, 2->-1, 3->0 */
            int8_t v0 = (code == 1u) ? 1 : ((code == 2u) ? -1 : 0);
            zr_lut4_trit_val[0][b][k] = v0;
            zr_lut4_pos_mask[0][b][k] = (v0 == 1)  ? ~0ULL : 0ULL;
            zr_lut4_neg_mask[0][b][k] = (v0 == -1) ? ~0ULL : 0ULL;
            /* mode 1: 0->-1, 1->0, 2->+1, 3->0 */
            int8_t v1 = (code == 2u) ? 1 : ((code == 0u) ? -1 : 0);
            zr_lut4_trit_val[1][b][k] = v1;
            zr_lut4_pos_mask[1][b][k] = (v1 == 1)  ? ~0ULL : 0ULL;
            zr_lut4_neg_mask[1][b][k] = (v1 == -1) ? ~0ULL : 0ULL;
        }
    }
    zr_lut4_masks_ready = true;
}

static double zr_ternary_lut4_dot_scalar(const uint8_t *pbytes, const double *x_ptr, size_t n, int mode) {
    double pos_acc = 0.0;
    double neg_acc = 0.0;
    size_t quads = n >> 2;
    for (size_t q = 0; q < quads; q++) {
        const int8_t *tv = zr_lut4_trit_val[mode][pbytes[q]];
        const double *xq = x_ptr + (q << 2);
        if (tv[0] > 0) pos_acc += xq[0]; else if (tv[0] < 0) neg_acc += xq[0];
        if (tv[1] > 0) pos_acc += xq[1]; else if (tv[1] < 0) neg_acc += xq[1];
        if (tv[2] > 0) pos_acc += xq[2]; else if (tv[2] < 0) neg_acc += xq[2];
        if (tv[3] > 0) pos_acc += xq[3]; else if (tv[3] < 0) neg_acc += xq[3];
    }
    size_t rem = n & 3u;
    if (rem > 0u) {
        const int8_t *tv = zr_lut4_trit_val[mode][pbytes[quads]];
        const double *xq = x_ptr + (quads << 2);
        for (size_t k = 0; k < rem; k++) {
            if (tv[k] > 0) pos_acc += xq[k];
            else if (tv[k] < 0) neg_acc += xq[k];
        }
    }
    return pos_acc - neg_acc;
}

#if ZR_BUF_X86_64_AVX2
static inline __attribute__((target("avx2"))) double zr_lut4_hsum256(__m256d v) {
    __m128d lo = _mm256_castpd256_pd128(v);
    __m128d hi = _mm256_extractf128_pd(v, 1);
    __m128d s2 = _mm_add_pd(lo, hi);
    return _mm_cvtsd_f64(_mm_add_sd(s2, _mm_unpackhi_pd(s2, s2)));
}

static __attribute__((target("avx2"))) double zr_ternary_lut4_dot_avx2(
    const uint8_t *pbytes, const double *x_ptr, size_t n, int mode)
{
    size_t quads = n >> 2;
    const uint64_t (*pmask)[4] = zr_lut4_pos_mask[mode];
    const uint64_t (*nmask)[4] = zr_lut4_neg_mask[mode];

    __m256d pos0 = _mm256_setzero_pd();
    __m256d neg0 = _mm256_setzero_pd();
    __m256d pos1 = _mm256_setzero_pd();
    __m256d neg1 = _mm256_setzero_pd();

    size_t q = 0;
    for (; q + 1u < quads; q += 2u) {
        uint8_t b0 = pbytes[q];
        uint8_t b1 = pbytes[q + 1u];
        __m256d vx0 = _mm256_loadu_pd(x_ptr + (q << 2));
        __m256d vx1 = _mm256_loadu_pd(x_ptr + ((q + 1u) << 2));
        __m256d mp0 = _mm256_castsi256_pd(_mm256_loadu_si256((const __m256i *)pmask[b0]));
        __m256d mn0 = _mm256_castsi256_pd(_mm256_loadu_si256((const __m256i *)nmask[b0]));
        __m256d mp1 = _mm256_castsi256_pd(_mm256_loadu_si256((const __m256i *)pmask[b1]));
        __m256d mn1 = _mm256_castsi256_pd(_mm256_loadu_si256((const __m256i *)nmask[b1]));
        pos0 = _mm256_add_pd(pos0, _mm256_and_pd(vx0, mp0));
        neg0 = _mm256_add_pd(neg0, _mm256_and_pd(vx0, mn0));
        pos1 = _mm256_add_pd(pos1, _mm256_and_pd(vx1, mp1));
        neg1 = _mm256_add_pd(neg1, _mm256_and_pd(vx1, mn1));
    }
    for (; q < quads; q++) {
        uint8_t b = pbytes[q];
        __m256d vx = _mm256_loadu_pd(x_ptr + (q << 2));
        __m256d mp = _mm256_castsi256_pd(_mm256_loadu_si256((const __m256i *)pmask[b]));
        __m256d mn = _mm256_castsi256_pd(_mm256_loadu_si256((const __m256i *)nmask[b]));
        pos0 = _mm256_add_pd(pos0, _mm256_and_pd(vx, mp));
        neg0 = _mm256_add_pd(neg0, _mm256_and_pd(vx, mn));
    }

    __m256d net = _mm256_sub_pd(_mm256_add_pd(pos0, pos1), _mm256_add_pd(neg0, neg1));
    double total = zr_lut4_hsum256(net);

    size_t rem = n & 3u;
    if (rem > 0u) {
        const int8_t *tv = zr_lut4_trit_val[mode][pbytes[quads]];
        const double *xq = x_ptr + (quads << 2);
        for (size_t k = 0; k < rem; k++) {
            if (tv[k] > 0) total += xq[k];
            else if (tv[k] < 0) total -= xq[k];
        }
    }
    return total;
}
#endif

static bool bi_ternary_lut4_dot(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 3 && argc != 4) {
        return vm_error(vm, "ternary_lut4_dot(packed_bytes, act_floats, n [, mode]) expects 3 or 4 arguments");
    }
    if (!IS_NUM(argv[2]) || !isfinite(argv[2].as.num) || argv[2].as.num < 0.0 || floor(argv[2].as.num) != argv[2].as.num) {
        return vm_error(vm, "ternary_lut4_dot(): n must be a non-negative integer");
    }
    int mode = 0;
    if (argc == 4) {
        if (!IS_NUM(argv[3]) || (argv[3].as.num != 0.0 && argv[3].as.num != 1.0)) {
            return vm_error(vm, "ternary_lut4_dot(): optional mode must be 0 (bitnet) or 1 (pbw)");
        }
        mode = (int)argv[3].as.num;
    }
    size_t n = (size_t)argv[2].as.num;
    if (n > 67108864u) {
        return vm_error(vm, "ternary_lut4_dot(): n exceeds limit (67108864)");
    }
    size_t need_bytes = (n + 3u) >> 2;

    uint8_t stack_pb[512];
    const uint8_t *pbytes = NULL;
    uint8_t *heap_pb = NULL;
    if (IS_BYTES(argv[0])) {
        PbBytes *pb = AS_BYTES(argv[0]);
        if (pb->len < need_bytes) {
            return vm_error(vm, "ternary_lut4_dot(): packed_bytes length %zu < %zu", pb->len, need_bytes);
        }
        pbytes = pb->data;
    } else if (IS_STR(argv[0])) {
        PbStr *ps = AS_STR(argv[0]);
        if (ps->len < need_bytes) {
            return vm_error(vm, "ternary_lut4_dot(): packed string length %zu < %zu", ps->len, need_bytes);
        }
        pbytes = (const uint8_t *)ps->chars;
    } else if (IS_ARRAY(argv[0])) {
        PbArray *pa = AS_ARRAY(argv[0]);
        if (pa->len < need_bytes) {
            return vm_error(vm, "ternary_lut4_dot(): packed array length %zu < %zu", pa->len, need_bytes);
        }
        uint8_t *dst_pb = (need_bytes <= sizeof(stack_pb)) ? stack_pb : (heap_pb = (uint8_t *)zr_xmalloc(need_bytes ? need_bytes : 1u));
        for (size_t i = 0; i < need_bytes; i++) {
            if (!IS_NUM(pa->items[i]) || pa->items[i].as.num < 0.0 || pa->items[i].as.num > 255.0) {
                free(heap_pb);
                return vm_error(vm, "ternary_lut4_dot(): packed_bytes[%zu] must be a byte 0..255", i);
            }
            dst_pb[i] = (uint8_t)pa->items[i].as.num;
        }
        pbytes = dst_pb;
    } else {
        return vm_error(vm, "ternary_lut4_dot(): packed_bytes must be bytes, string, or byte array");
    }

    double stack_x[1024];
    const double *x_ptr = NULL;
    double *heap_x = NULL;
    if (IS_F64BUF(argv[1])) {
        PbF64Buf *xf = AS_F64BUF(argv[1]);
        if (xf->len < n) {
            free(heap_pb);
            return vm_error(vm, "ternary_lut4_dot(): act_floats f64buf length %zu < %zu", xf->len, n);
        }
        x_ptr = xf->data;
    } else if (IS_ARRAY(argv[1])) {
        PbArray *xa = AS_ARRAY(argv[1]);
        if (xa->len < n) {
            free(heap_pb);
            return vm_error(vm, "ternary_lut4_dot(): act_floats array length %zu < %zu", xa->len, n);
        }
        double *dst_x = (n <= 1024u) ? stack_x : (heap_x = (double *)zr_xmalloc((n ? n : 1u) * sizeof(double)));
        for (size_t i = 0; i < n; i++) {
            if (!IS_NUM(xa->items[i])) {
                free(heap_pb);
                free(heap_x);
                return vm_error(vm, "ternary_lut4_dot(): act_floats[%zu] is not numeric", i);
            }
            dst_x[i] = xa->items[i].as.num;
        }
        x_ptr = dst_x;
    } else {
        free(heap_pb);
        return vm_error(vm, "ternary_lut4_dot(): act_floats must be f64buf or array");
    }

    if (n == 0u) {
        free(heap_pb);
        free(heap_x);
        *out = val_num(0.0);
        return true;
    }

    zr_lut4_init_masks();
    double dot = 0.0;
#if ZR_BUF_X86_64_AVX2
    if (zr_matvec_use_avx2_fma()) {
        dot = zr_ternary_lut4_dot_avx2(pbytes, x_ptr, n, mode);
    } else
#endif
    {
        dot = zr_ternary_lut4_dot_scalar(pbytes, x_ptr, n, mode);
    }

    free(heap_pb);
    free(heap_x);
    *out = val_num(dot);
    return true;
}

/* ============================================================================
 * 2. VM-Level Taint Tracking (`TAINT_SECRET`, `TAINT_PII`)
 * ============================================================================ */

static uint8_t zr_collect_value_taint(PbValue v, int depth) {
    uint8_t t = v.taint;
    if (depth > 8 || v.tag != VAL_OBJ || !v.as.obj) return t;
    if (v.as.obj->type == OBJ_ARRAY) {
        PbArray *a = (PbArray *)v.as.obj;
        for (size_t i = 0; i < a->len; i++) {
            t |= zr_collect_value_taint(a->items[i], depth + 1);
            if (t == (TAINT_SECRET | TAINT_PII)) break;
        }
    } else if (v.as.obj->type == OBJ_MAP) {
        PbMap *m = (PbMap *)v.as.obj;
        for (size_t i = 0; i < m->used; i++) {
            if (m->entries[i].active && m->entries[i].key) {
                t |= zr_collect_value_taint(m->entries[i].val, depth + 1);
                if (t == (TAINT_SECRET | TAINT_PII)) break;
            }
        }
    }
    return t;
}

static const char *zr_taint_label(uint8_t t) {
    uint8_t m = t & (TAINT_SECRET | TAINT_PII);
    if (m == (TAINT_SECRET | TAINT_PII)) return "secret+pii";
    if (m == TAINT_SECRET) return "secret";
    if (m == TAINT_PII) return "pii";
    return "clean";
}

static bool zr_check_taint_sink(PbVM *vm, PbValue v, const char *sink_name) {
    if (!vm->taint_guard_enabled) return true;
    uint8_t t = zr_collect_value_taint(v, 0);
    if (t != 0) {
        return vm_error(vm,
            "Taint violation: attempted to output unredacted TAINT_SECRET/TAINT_PII value (%s) in %s",
            zr_taint_label(t), sink_name ? sink_name : "sink");
    }
    return true;
}

static bool zr_env_name_is_sensitive(const char *name) {
    if (!name || !*name) return false;
    return zr_str_contains_ci_ascii(name, "KEY") ||
           zr_str_contains_ci_ascii(name, "TOKEN") ||
           zr_str_contains_ci_ascii(name, "SECRET") ||
           zr_str_contains_ci_ascii(name, "PASSWORD") ||
           zr_str_contains_ci_ascii(name, "CRN");
}

static bool bi_taint_secret(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1) return vm_error(vm, "taint_secret(v) expects 1 argument");
    *out = val_with_taint(argv[0], (uint8_t)(argv[0].taint | TAINT_SECRET));
    return true;
}

static bool bi_taint_pii(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1) return vm_error(vm, "taint_pii(v) expects 1 argument");
    *out = val_with_taint(argv[0], (uint8_t)(argv[0].taint | TAINT_PII));
    return true;
}

static bool bi_taint_get(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1) return vm_error(vm, "taint_get(v) expects 1 argument");
    uint8_t t = zr_collect_value_taint(argv[0], 0);
    *out = val_obj(pb_str_c(vm, zr_taint_label(t)));
    return true;
}

static bool bi_is_tainted(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1) return vm_error(vm, "is_tainted(v) expects 1 argument");
    *out = val_bool(zr_collect_value_taint(argv[0], 0) != 0);
    return true;
}

static PbValue zr_sanitize_value_recursive(PbVM *vm, PbValue v, int depth) {
    v.taint = TAINT_CLEAN;
    if (depth > 8 || v.tag != VAL_OBJ || !v.as.obj) return v;
    if (v.as.obj->type == OBJ_ARRAY) {
        PbArray *a = (PbArray *)v.as.obj;
        for (size_t i = 0; i < a->len; i++) {
            a->items[i] = zr_sanitize_value_recursive(vm, a->items[i], depth + 1);
        }
    } else if (v.as.obj->type == OBJ_MAP) {
        PbMap *m = (PbMap *)v.as.obj;
        for (size_t i = 0; i < m->used; i++) {
            if (m->entries[i].active && m->entries[i].key) {
                m->entries[i].val = zr_sanitize_value_recursive(vm, m->entries[i].val, depth + 1);
            }
        }
    }
    return v;
}

static bool bi_sanitize_taint(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1) return vm_error(vm, "sanitize_taint(v) expects 1 argument");
    *out = zr_sanitize_value_recursive(vm, argv[0], 0);
    return true;
}

static bool bi_redact_secret(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1) return vm_error(vm, "redact_secret(v) expects 1 argument");
    if (!IS_STR(argv[0])) {
        *out = val_obj(pb_str_c(vm, "***"));
        return true;
    }
    PbStr *s = AS_STR(argv[0]);
    if (s->len <= 6) {
        *out = val_obj(pb_str_c(vm, "***"));
        return true;
    }
    char buf[16];
    memcpy(buf, s->chars, 2);
    memcpy(buf + 2, "***", 3);
    memcpy(buf + 5, s->chars + s->len - 2, 2);
    buf[7] = '\0';
    *out = val_obj(pb_str_new(vm, buf, 7));
    return true;
}

static bool bi_vm_set_taint_guard(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1) return vm_error(vm, "vm_set_taint_guard(enabled) expects 1 boolean");
    bool prev = vm->taint_guard_enabled;
    bool next = val_truthy(argv[0]);
    if (vm->taint_guard_locked && !next) {
        return vm_error(vm, "permission denied: taint guard is locked via --strict-taint and cannot be disabled");
    }
    vm->taint_guard_enabled = next;
    *out = val_bool(prev);
    return true;
}

/* ============================================================================
 * 3. Per-Module Capability Map Helper (`caps{ ... }`)
 * ============================================================================ */

static uint32_t zr_cap_bit_from_key(const char *k) {
    if (!k) return 0;
    if (strcmp(k, "fs") == 0)     return CAP_FS;
    if (strcmp(k, "net") == 0)    return CAP_NET;
    if (strcmp(k, "http") == 0)   return CAP_HTTP;
    if (strcmp(k, "sqlite") == 0) return CAP_SQLITE;
    if (strcmp(k, "ffi") == 0)    return CAP_FFI;
    if (strcmp(k, "exec") == 0)   return CAP_EXEC;
    if (strcmp(k, "gfx") == 0)    return CAP_GFX;
    if (strcmp(k, "spawn") == 0)  return CAP_SPAWN;
    if (strcmp(k, "env") == 0)    return CAP_ENV;
    if (strcmp(k, "all") == 0)    return CAP_ALL;
    return 0;
}

static bool zr_cap_val_is_deny(PbValue v) {
    if (IS_NIL(v)) return true;
    if (IS_BOOL(v)) return !v.as.b;
    if (IS_NUM(v)) return v.as.num == 0.0;
    if (IS_STR(v)) {
        const char *s = AS_STR(v)->chars;
        return zr_strcasecmp_ascii(s, "none") == 0 ||
               zr_strcasecmp_ascii(s, "deny") == 0 ||
               zr_strcasecmp_ascii(s, "false") == 0 ||
               zr_strcasecmp_ascii(s, "off") == 0 ||
               strcmp(s, "0") == 0;
    }
    return false;
}

static bool zr_parse_caps_map(PbVM *vm, PbValue map_val, uint32_t *out_mask) {
    if (!IS_MAP(map_val)) {
        return vm_error(vm, "capabilities specification must be a map");
    }
    PbMap *m = AS_MAP(map_val);
    if (m->len == 0) {
        *out_mask = 0u;
        return true;
    }
    bool has_positive = false;
    bool has_deny = false;
    bool explicit_http = false;
    for (size_t i = 0; i < m->used; i++) {
        if (!m->entries[i].active || !m->entries[i].key) continue;
        const char *k = m->entries[i].key->chars;
        if (strcmp(k, "http") == 0) explicit_http = true;
        if (zr_cap_val_is_deny(m->entries[i].val)) has_deny = true;
        else has_positive = true;
    }
    /*
     * Support both allowlist style (`caps{ fs: true }`) and denylist style
     * (`caps{ fs: "none", net: "none" }`):
     * - Pure positive grants start from 0 and enable only listed capabilities.
     * - Any explicit "none"/false entry starts from CAP_ALL and strips denied bits
     *   (while keeping explicitly granted bits).
     */
    uint32_t mask = (has_positive && !has_deny) ? 0u : CAP_ALL;
    for (size_t i = 0; i < m->used; i++) {
        if (!m->entries[i].active || !m->entries[i].key) continue;
        const char *k = m->entries[i].key->chars;
        uint32_t bit = zr_cap_bit_from_key(k);
        if (bit == 0) {
            return vm_error(vm, "unknown capability '%s' in caps map", k);
        }
        bool deny = zr_cap_val_is_deny(m->entries[i].val);
        if (deny) {
            mask &= ~bit;
            if (bit == CAP_NET && !explicit_http) {
                mask &= ~CAP_HTTP;
            }
        } else {
            mask |= bit;
            if (bit == CAP_NET && !explicit_http && (has_positive && !has_deny)) {
                mask |= CAP_HTTP;
            }
        }
    }
    *out_mask = mask;
    return true;
}

/* ============================================================================
 * 4. Deterministic Flight-Recorder & Time-Travel Replay (`.pbrec` JSONL)
 * ============================================================================ */

static void zr_flight_free_events(PbVM *vm) {
    if (vm->flight_events) {
        for (size_t i = 0; i < vm->flight_event_count; i++) {
            free(vm->flight_events[i].str_val);
        }
        free(vm->flight_events);
        vm->flight_events = NULL;
    }
    vm->flight_event_count = 0;
    vm->flight_replay_cursor = 0;
}

static void zr_flight_cleanup_vm(PbVM *vm) {
    if (vm->flight_rec_fp) {
        fflush(vm->flight_rec_fp);
        fclose(vm->flight_rec_fp);
        vm->flight_rec_fp = NULL;
    }
    vm->flight_recording = false;
    vm->flight_replaying = false;
    zr_flight_free_events(vm);
}

static void zr_flight_write_json_str(FILE *fp, const char *s, size_t len) {
    fputc('"', fp);
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        switch (c) {
            case '"':  fputs("\\\"", fp); break;
            case '\\': fputs("\\\\", fp); break;
            case '\n': fputs("\\n", fp); break;
            case '\r': fputs("\\r", fp); break;
            case '\t': fputs("\\t", fp); break;
            default:
                if (c < 0x20) fprintf(fp, "\\u%04x", (unsigned)c);
                else fputc((int)c, fp);
                break;
        }
    }
    fputc('"', fp);
}

static void zr_flight_record_num(PbVM *vm, const char *fn_name, double val) {
    if (!vm->flight_recording || !vm->flight_rec_fp) return;
    uint64_t seq = vm->flight_seq++;
    fprintf(vm->flight_rec_fp, "{\"seq\":%llu,\"fn\":\"%s\",\"type\":\"num\",\"ret\":%.17g}\n",
            (unsigned long long)seq, fn_name, val);
    fflush(vm->flight_rec_fp);
}

static void zr_flight_record_nil(PbVM *vm, const char *fn_name) {
    if (!vm->flight_recording || !vm->flight_rec_fp) return;
    uint64_t seq = vm->flight_seq++;
    fprintf(vm->flight_rec_fp, "{\"seq\":%llu,\"fn\":\"%s\",\"type\":\"nil\",\"ret\":null}\n",
            (unsigned long long)seq, fn_name);
    fflush(vm->flight_rec_fp);
}

static void zr_flight_record_str(PbVM *vm, const char *fn_name, const char *type_tag, const char *s, size_t len) {
    if (!vm->flight_recording || !vm->flight_rec_fp) return;
    uint64_t seq = vm->flight_seq++;
    fprintf(vm->flight_rec_fp, "{\"seq\":%llu,\"fn\":\"%s\",\"type\":\"%s\",\"ret\":",
            (unsigned long long)seq, fn_name, type_tag ? type_tag : "str");
    zr_flight_write_json_str(vm->flight_rec_fp, s ? s : "", len);
    fputs("}\n", vm->flight_rec_fp);
    fflush(vm->flight_rec_fp);
}

static bool zr_flight_replay_next(PbVM *vm, const char *expected_fn, const ZrFlightEvent **out_ev) {
    if (vm->flight_replay_cursor >= vm->flight_event_count) {
        return vm_error(vm,
            "Flight replay divergence: trace exhausted at seq %zu while calling '%s'",
            vm->flight_replay_cursor, expected_fn);
    }
    const ZrFlightEvent *ev = &vm->flight_events[vm->flight_replay_cursor];
    if (strcmp(ev->fn, expected_fn) != 0) {
        return vm_error(vm,
            "Flight replay divergence at seq %llu: trace expected '%s', program called '%s'",
            (unsigned long long)ev->seq, ev->fn, expected_fn);
    }
    vm->flight_replay_cursor++;
    *out_ev = ev;
    return true;
}

static const char *zr_pbrec_skip_ws(const char *p) {
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
    return p;
}

static bool zr_pbrec_parse_json_str(const char **pp, char **out_s, size_t *out_len) {
    const char *p = zr_pbrec_skip_ws(*pp);
    if (*p != '"') return false;
    p++;
    ZrBuf b;
    zr_buf_init(&b);
    while (*p && *p != '"') {
        if (*p == '\\') {
            p++;
            if (!*p) { zr_buf_free(&b); return false; }
            switch (*p) {
                case '"':  zr_buf_push_u8(&b, '"'); p++; break;
                case '\\': zr_buf_push_u8(&b, '\\'); p++; break;
                case '/':  zr_buf_push_u8(&b, '/'); p++; break;
                case 'n':  zr_buf_push_u8(&b, '\n'); p++; break;
                case 'r':  zr_buf_push_u8(&b, '\r'); p++; break;
                case 't':  zr_buf_push_u8(&b, '\t'); p++; break;
                case 'u': {
                    p++;
                    unsigned code = 0;
                    for (int k = 0; k < 4; k++) {
                        char hc = *p;
                        if (!hc) { zr_buf_free(&b); return false; }
                        code <<= 4;
                        if (hc >= '0' && hc <= '9') code |= (unsigned)(hc - '0');
                        else if (hc >= 'a' && hc <= 'f') code |= (unsigned)(hc - 'a' + 10);
                        else if (hc >= 'A' && hc <= 'F') code |= (unsigned)(hc - 'A' + 10);
                        else { zr_buf_free(&b); return false; }
                        p++;
                    }
                    zr_buf_push_u8(&b, (uint8_t)(code & 0xFFu));
                    break;
                }
                default:
                    zr_buf_push_u8(&b, (uint8_t)*p++);
                    break;
            }
        } else {
            zr_buf_push_u8(&b, (uint8_t)*p++);
        }
    }
    if (*p != '"') { zr_buf_free(&b); return false; }
    p++;
    *pp = p;
    size_t n = 0;
    *out_s = zr_buf_take(&b, &n);
    *out_len = n;
    return true;
}

static bool zr_pbrec_parse_line(const char *line, ZrFlightEvent *ev) {
    memset(ev, 0, sizeof(*ev));
    const char *p = zr_pbrec_skip_ws(line);
    if (*p != '{') return false;
    p++;
    while (*p && *p != '}') {
        p = zr_pbrec_skip_ws(p);
        if (*p == ',') { p++; continue; }
        if (*p == '}') break;
        char *key = NULL;
        size_t klen = 0;
        if (!zr_pbrec_parse_json_str(&p, &key, &klen)) return false;
        p = zr_pbrec_skip_ws(p);
        if (*p != ':') { free(key); return false; }
        p = zr_pbrec_skip_ws(p + 1);

        if (strcmp(key, "seq") == 0) {
            char *endp = NULL;
            ev->seq = (uint64_t)strtoull(p, &endp, 10);
            if (endp == p) { free(key); return false; }
            p = endp;
        } else if (strcmp(key, "fn") == 0) {
            char *sv = NULL; size_t sl = 0;
            if (!zr_pbrec_parse_json_str(&p, &sv, &sl)) { free(key); return false; }
            snprintf(ev->fn, sizeof(ev->fn), "%s", sv);
            free(sv);
        } else if (strcmp(key, "type") == 0) {
            char *sv = NULL; size_t sl = 0;
            if (!zr_pbrec_parse_json_str(&p, &sv, &sl)) { free(key); return false; }
            snprintf(ev->type, sizeof(ev->type), "%s", sv);
            free(sv);
        } else if (strcmp(key, "ret") == 0) {
            if (strncmp(p, "null", 4) == 0) {
                ev->is_nil = true;
                p += 4;
            } else if (*p == '"') {
                if (!zr_pbrec_parse_json_str(&p, &ev->str_val, &ev->str_len)) {
                    free(key);
                    return false;
                }
            } else {
                char *endp = NULL;
                ev->num_val = strtod(p, &endp);
                if (endp == p) { free(key); return false; }
                p = endp;
            }
        } else {
            /* Skip unknown field */
            if (*p == '"') {
                char *tmp = NULL; size_t tl = 0;
                if (!zr_pbrec_parse_json_str(&p, &tmp, &tl)) { free(key); return false; }
                free(tmp);
            } else {
                while (*p && *p != ',' && *p != '}') p++;
            }
        }
        free(key);
    }
    return ev->fn[0] != '\0';
}

static bool zr_flight_start_record_file(PbVM *vm, const char *path) {
    if (vm->flight_replaying) {
        return vm_error(vm, "cannot start flight recording while replay is active");
    }
    if (vm->flight_rec_fp) {
        fclose(vm->flight_rec_fp);
        vm->flight_rec_fp = NULL;
    }
    FILE *fp = fopen(path, "wb");
    if (!fp) {
        return vm_error(vm, "flight_record_start(): cannot open '%s' for writing", path);
    }
    vm->flight_rec_fp = fp;
    vm->flight_recording = true;
    vm->flight_seq = 0;
    return true;
}

static bool zr_flight_start_replay_file(PbVM *vm, const char *path) {
    if (vm->flight_recording) {
        return vm_error(vm, "cannot start flight replay while recording is active");
    }
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        return vm_error(vm, "flight_replay_start(): cannot open '%s'", path);
    }
    zr_flight_free_events(vm);
    size_t cap = 0;
    size_t line_cap = 4096;
    char *line = (char *)zr_xmalloc(line_cap);
    size_t len = 0;
    int ch;
    bool ok = true;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') {
            line[len] = '\0';
            const char *t = zr_pbrec_skip_ws(line);
            if (*t) {
                ZrFlightEvent ev;
                if (!zr_pbrec_parse_line(t, &ev)) {
                    ok = false;
                    break;
                }
                if (vm->flight_event_count == cap) {
                    cap = cap == 0 ? 64 : cap * 2;
                    vm->flight_events = (ZrFlightEvent *)zr_xrealloc(vm->flight_events, cap * sizeof(ZrFlightEvent));
                }
                vm->flight_events[vm->flight_event_count++] = ev;
            }
            len = 0;
        } else {
            if (len + 2 >= line_cap) {
                line_cap *= 2;
                line = (char *)zr_xrealloc(line, line_cap);
            }
            line[len++] = (char)ch;
        }
    }
    if (ok && len > 0) {
        line[len] = '\0';
        const char *t = zr_pbrec_skip_ws(line);
        if (*t) {
            ZrFlightEvent ev;
            if (!zr_pbrec_parse_line(t, &ev)) ok = false;
            else {
                if (vm->flight_event_count == cap) {
                    cap = cap == 0 ? 64 : cap * 2;
                    vm->flight_events = (ZrFlightEvent *)zr_xrealloc(vm->flight_events, cap * sizeof(ZrFlightEvent));
                }
                vm->flight_events[vm->flight_event_count++] = ev;
            }
        }
    }
    free(line);
    fclose(fp);
    if (!ok) {
        zr_flight_free_events(vm);
        return vm_error(vm, "flight_replay_start(): malformed .pbrec trace '%s'", path);
    }
    vm->flight_replaying = true;
    vm->flight_replay_cursor = 0;
    return true;
}

static bool bi_flight_record_start(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (!vm_effective_cap(vm, CAP_FS)) {
        return vm_error(vm, "capability denied: flight_record_start requires --allow-fs");
    }
    if (argc != 1 || !IS_STR(argv[0])) {
        return vm_error(vm, "flight_record_start(path) expects 1 string");
    }
    if (!zr_flight_start_record_file(vm, AS_STR(argv[0])->chars)) return false;
    *out = val_bool(true);
    return true;
}

static bool bi_flight_record_stop(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    (void)argc; (void)argv;
    uint64_t n = vm->flight_seq;
    if (vm->flight_rec_fp) {
        fflush(vm->flight_rec_fp);
        fclose(vm->flight_rec_fp);
        vm->flight_rec_fp = NULL;
    }
    vm->flight_recording = false;
    *out = val_num((double)n);
    return true;
}

static bool bi_flight_replay_start(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (!vm_effective_cap(vm, CAP_FS)) {
        return vm_error(vm, "capability denied: flight_replay_start requires --allow-fs");
    }
    if (argc != 1 || !IS_STR(argv[0])) {
        return vm_error(vm, "flight_replay_start(path) expects 1 string");
    }
    if (!zr_flight_start_replay_file(vm, AS_STR(argv[0])->chars)) return false;
    *out = val_num((double)vm->flight_event_count);
    return true;
}

static bool bi_flight_replay_stop(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    (void)argc; (void)argv;
    size_t cur = vm->flight_replay_cursor;
    vm->flight_replaying = false;
    zr_flight_free_events(vm);
    *out = val_num((double)cur);
    return true;
}

/* ============================================================================
 * 5. Hotspot Profiler Builtins & Report Generator (`pblang prof`)
 * ============================================================================ */

typedef struct {
    const char *name;
    const char *file;
    uint64_t    calls;
    uint64_t    self_ns;
    uint64_t    total_ns;
    bool        jitted;
} ZrProfEntry;

static int zr_prof_cmp_desc(const void *a, const void *b) {
    const ZrProfEntry *pa = (const ZrProfEntry *)a;
    const ZrProfEntry *pb = (const ZrProfEntry *)b;
    if (pa->self_ns > pb->self_ns) return -1;
    if (pa->self_ns < pb->self_ns) return 1;
    if (pa->total_ns > pb->total_ns) return -1;
    if (pa->total_ns < pb->total_ns) return 1;
    return 0;
}

static void zr_prof_scan_list(PbObj *head, ZrProfEntry **entries, size_t *cnt, size_t *cap) {
    for (PbObj *o = head; o != NULL; o = o->next) {
        if (o->type == OBJ_FUNC) {
            PbFunc *fn = (PbFunc *)o;
            if (fn->prof_calls > 0) {
                if (*cnt == *cap) {
                    *cap = (*cap == 0) ? 32 : (*cap * 2);
                    *entries = (ZrProfEntry *)zr_xrealloc(*entries, (*cap) * sizeof(ZrProfEntry));
                }
                ZrProfEntry *e = &(*entries)[(*cnt)++];
                e->name = (fn->name && fn->name->len > 0) ? fn->name->chars : "<anon>";
                e->file = (fn->source_name && fn->source_name->len > 0) ? fn->source_name->chars : "<script>";
                e->calls = fn->prof_calls;
                e->self_ns = fn->prof_self_ns;
                e->total_ns = fn->prof_total_ns;
                e->jitted = (fn->jit_fn != NULL);
            }
        }
    }
}

static void zr_prof_collect_and_format(PbVM *vm, bool as_json, const char *svg_out_path, ZrBuf *out_text) {
    ZrProfEntry *entries = NULL;
    size_t cnt = 0, cap = 0;
    zr_prof_scan_list(vm->objects, &entries, &cnt, &cap);
    zr_prof_scan_list(vm->nursery_objects, &entries, &cnt, &cap);
    if (cnt > 1) qsort(entries, cnt, sizeof(ZrProfEntry), zr_prof_cmp_desc);

    uint64_t sum_self_ns = 0;
    for (size_t i = 0; i < cnt; i++) sum_self_ns += entries[i].self_ns;

    if (as_json) {
        zr_buf_append_cstr(out_text, "{\"functions\":[");
        for (size_t i = 0; i < cnt; i++) {
            if (i > 0) zr_buf_push_u8(out_text, ',');
            char row[512];
            snprintf(row, sizeof(row),
                "{\"name\":\"%.120s\",\"calls\":%llu,\"self_ms\":%.4f,\"total_ms\":%.4f,\"jit\":%s}",
                entries[i].name,
                (unsigned long long)entries[i].calls,
                (double)entries[i].self_ns / 1e6,
                (double)entries[i].total_ns / 1e6,
                entries[i].jitted ? "true" : "false");
            zr_buf_append_cstr(out_text, row);
        }
        char tail[256];
        snprintf(tail, sizeof(tail),
            "],\"total_self_ms\":%.4f,\"jit_compiled\":%zu,\"nursery_gc\":%zu,\"full_gc\":%zu}\n",
            (double)sum_self_ns / 1e6, vm->jit_compiled_functions,
            vm->nursery_collections, vm->full_collections);
        zr_buf_append_cstr(out_text, tail);
    } else {
        char hdr[256];
        snprintf(hdr, sizeof(hdr),
            "=== PBLang v%s Hotspot Profile (total self: %.3f ms, JIT fns: %zu) ===\n"
            "%-28s %10s %12s %12s %6s\n",
            PBLANG_ZR_VERSION, (double)sum_self_ns / 1e6, vm->jit_compiled_functions,
            "Function", "Calls", "Self (ms)", "Total (ms)", "JIT");
        zr_buf_append_cstr(out_text, hdr);
        for (size_t i = 0; i < cnt; i++) {
            char row[256];
            snprintf(row, sizeof(row), "%-28.28s %10llu %12.3f %12.3f %6s\n",
                entries[i].name,
                (unsigned long long)entries[i].calls,
                (double)entries[i].self_ns / 1e6,
                (double)entries[i].total_ns / 1e6,
                entries[i].jitted ? "yes" : "no");
            zr_buf_append_cstr(out_text, row);
        }
    }

    if (svg_out_path && *svg_out_path) {
        FILE *sf = fopen(svg_out_path, "wb");
        if (sf) {
            size_t rows = cnt > 20 ? 20 : cnt;
            unsigned height = (unsigned)(80 + rows * 30);
            fprintf(sf, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"820\" height=\"%u\" viewBox=\"0 0 820 %u\">\n", height, height);
            fprintf(sf, "<rect width=\"100%%\" height=\"100%%\" fill=\"#0f172a\"/>\n");
            fprintf(sf, "<text x=\"20\" y=\"32\" fill=\"#f8fafc\" font-family=\"monospace\" font-size=\"16\">PBLang v%s Hotspot Flame Bars (total %.3f ms)</text>\n",
                    PBLANG_ZR_VERSION, (double)sum_self_ns / 1e6);
            double denom = sum_self_ns > 0 ? (double)sum_self_ns : 1.0;
            for (size_t i = 0; i < rows; i++) {
                double frac = (double)entries[i].self_ns / denom;
                int bw = (int)(frac * 560.0);
                if (bw < 4) bw = 4;
                unsigned y = (unsigned)(50 + i * 30);
                const char *color = entries[i].jitted ? "#22c55e" : "#f97316";
                fprintf(sf, "<rect x=\"220\" y=\"%u\" width=\"%d\" height=\"22\" rx=\"3\" fill=\"%s\"/>\n", y, bw, color);
                fprintf(sf, "<text x=\"20\" y=\"%u\" fill=\"#e2e8f0\" font-family=\"monospace\" font-size=\"13\">%.24s</text>\n",
                        y + 15, entries[i].name);
                fprintf(sf, "<text x=\"%d\" y=\"%u\" fill=\"#cbd5e1\" font-family=\"monospace\" font-size=\"12\">%.2f ms (%llu calls)</text>\n",
                        228 + bw, y + 15, (double)entries[i].self_ns / 1e6, (unsigned long long)entries[i].calls);
            }
            fprintf(sf, "</svg>\n");
            fclose(sf);
        }
    }

    free(entries);
}

static bool bi_vm_set_prof(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    if (argc != 1) return vm_error(vm, "vm_set_prof(enabled) expects 1 boolean");
    bool prev = vm->prof_enabled;
    vm->prof_enabled = val_truthy(argv[0]);
    *out = val_bool(prev);
    return true;
}

static bool bi_vm_prof_stats(PbVM *vm, int argc, PbValue *argv, PbValue *out) {
    bool as_json = (argc >= 1) ? val_truthy(argv[0]) : true;
    ZrBuf buf;
    zr_buf_init(&buf);
    zr_prof_collect_and_format(vm, as_json, NULL, &buf);
    size_t len = 0;
    char *s = zr_buf_take(&buf, &len);
    *out = val_obj(pb_str_new(vm, s, len));
    free(s);
    return true;
}

#endif /* PBLANG_ZR_BUFFERS_TAINT_REPLAY_H */
