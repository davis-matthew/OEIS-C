/*
 * A349436  a(n) = A349434(n) + A349435(n).
 * https://oeis.org/A349436
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A349434(n) + A349435(n), where A349434(n) = Sum_{d|n}
 *            A129283(n/d)*A349337(d) and A349435(n) = Sum_{d|n}
 *            A230593(n/d)*A347084(d); computed over the divisors of n
 * Range:     i8 n <= 511, i16 n <= 20000, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* ---------- A349434 ---------- */

static seq_t A230593_val(uint64_t m)
{
    seq_t s = (seq_t)m;
    uint64_t t = m;
    for (uint64_t p = 2; p <= t / p; p += (p == 2 ? 1 : 2)) {
        if (t % p == 0) {
            while (t % p == 0) t /= p;
            s += (seq_t)(m / p);
        }
    }
    if (t > 1) s += (seq_t)(m / t);
    return s;
}

static seq_t A129283_val(uint64_t m)
{
    seq_t s = (seq_t)m;
    uint64_t t = m;
    for (uint64_t p = 2; p <= t / p; p += (p == 2 ? 1 : 2)) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; e++; }
            s += (seq_t)e * (seq_t)(m / p);
        }
    }
    if (t > 1) s += (seq_t)(m / t);
    return s;
}

static seq_t A349434_a(uint64_t N)
{
    if (N == 0) return (seq_t)0;

    size_t cap = 4;
    for (uint64_t i = 1; i <= N / i; i++) cap += 2;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!d) exit(1);
    size_t k = 0, small = 0;
    for (uint64_t i = 1; i <= N / i; i++) {
        if (N % i == 0) d[k++] = i;
    }
    small = k;
    for (size_t j = small; j-- > 0; ) {
        if (d[j] != N / d[j]) d[k++] = N / d[j];
    }

    seq_t *B = mem_new(seq_t, k);
    seq_t res = 0;
    for (size_t i = 0; i < k; i++) {
        if (i == 0) {
            B[0] = 1;
        } else {
            seq_t s = 0;
            for (size_t j = 0; j < i; j++) {
                if (d[i] % d[j] == 0)
                    s += A230593_val(d[i] / d[j]) * B[j];
            }
            B[i] = -s;
        }
        res += A129283_val(N / d[i]) * B[i];
    }
    mem_free(B);
    free(d);
    return res;
}

/* ---------- A349435 ---------- */

static int cmp_u64_a349435(const void *x, const void *y) {
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return (a > b) - (a < b);
}

static seq_t A129283_a349435(uint64_t e, const uint64_t *pr, size_t c) {
    seq_t der = 0;
    for (size_t i = 0; i < c; ++i) {
        uint64_t t = e;
        uint64_t k = 0;
        while (t % pr[i] == 0) { t /= pr[i]; ++k; }
        if (k) der += (seq_t)k * (seq_t)(e / pr[i]);
    }
    return (seq_t)e + der;
}

static seq_t A230593_a349435(uint64_t m, const uint64_t *pr, size_t c) {
    seq_t s = (seq_t)m;
    for (size_t i = 0; i < c; ++i) {
        if (m % pr[i] == 0) s += (seq_t)(m / pr[i]);
    }
    return s;
}

static seq_t A349435_a(uint64_t N) {
    if (N == 0) return 0;
    uint64_t pr[24], ex[24];
    size_t c = 0;
    uint64_t t = N;
    for (uint64_t p = 2; p * p <= t; p += (p == 2 ? 1 : 2)) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            pr[c] = p; ex[c++] = e;
        }
    }
    if (t > 1) { pr[c] = t; ex[c++] = 1; }

    size_t nd = 1;
    for (size_t i = 0; i < c; ++i) nd *= (size_t)(ex[i] + 1);
    uint64_t *d = (uint64_t *)malloc(nd * sizeof(uint64_t));
    size_t cnt = 1;
    d[0] = 1;
    for (size_t i = 0; i < c; ++i) {
        size_t base = cnt;
        uint64_t pw = 1;
        for (uint64_t k = 1; k <= ex[i]; ++k) {
            pw *= pr[i];
            for (size_t j = 0; j < base; ++j) d[cnt++] = d[j] * pw;
        }
    }
    qsort(d, cnt, sizeof(uint64_t), cmp_u64_a349435);

    seq_t *f = mem_new(seq_t, cnt);
    seq_t *g = mem_new(seq_t, cnt);
    for (size_t i = 0; i < cnt; ++i) f[i] = A129283_a349435(d[i], pr, c);
    g[0] = 1;
    for (size_t i = 1; i < cnt; ++i) {
        seq_t sum = 0;
        for (size_t j = 1; j <= i; ++j) {
            if (d[i] % d[j] == 0) {
                uint64_t q = d[i] / d[j];
                size_t lo = 0, hi = i;
                while (lo < hi) {
                    size_t mid = (lo + hi) / 2;
                    if (d[mid] < q) lo = mid + 1; else hi = mid;
                }
                sum += f[j] * g[lo];
            }
        }
        g[i] = -sum;
    }
    seq_t res = 0;
    for (size_t i = 0; i < cnt; ++i) {
        res += A230593_a349435(N / d[i], pr, c) * g[i];
    }
    mem_free(f);
    mem_free(g);
    free(d);
    return res;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    return A349434_a(N) + A349435_a(N);
}
