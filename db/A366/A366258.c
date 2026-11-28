/*
 * A366258  Dirichlet inverse of A366283, where A366283(n) = gcd(n,
 *          A366275(n)).
 * https://oeis.org/A366258
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1, and for n > 1, a(n) = -Sum_{d|n, d<n} A366283(n/d) *
 *            a(d), where A366283(n) = gcd(n, A366275(n))
 * Range:     i8 n <= 74, i16 n <= 8249, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t A366258_prime(unsigned k)
{
    unsigned cnt = 0;
    uint64_t c = 1;
    while (cnt < k) {
        ++c;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) ++cnt;
    }
    return c;
}

static idx_t A366258_rev(idx_t n)
{
    unsigned tz = 0;
    while (((n >> tz) & 1ULL) == 0ULL) ++tz;
    idx_t m = n >> tz;
    idx_t rev = 0;
    while (m) {
        rev = (rev << 1) | (m & 1ULL);
        m >>= 1;
    }
    return rev << tz;
}

/* gcd(n, A366275(n)) computed via prime exponents of A366275(n) */
static idx_t A366258_f(idx_t n)
{
    idx_t m = A366258_rev(n);
    unsigned pos[64];
    unsigned cnt = 0;
    unsigned bitpos = 1;
    while (m) {
        if (m & 1ULL) pos[cnt++] = bitpos;
        ++bitpos;
        m >>= 1;
    }
    idx_t g = 1;
    unsigned prev = 0;
    for (unsigned i = 0; i < cnt; ++i) {
        unsigned e = pos[i] - prev - 1;
        if (i + 1 == cnt) e += 1;
        prev = pos[i];
        if (e == 0) continue;
        uint64_t p = A366258_prime(i + 1);
        unsigned v = 0;
        idx_t t = n;
        while (v < e && t % p == 0) { t /= p; ++v; }
        for (unsigned j = 0; j < v; ++j) g *= (idx_t)p;
    }
    return g;
}

static seq_t *A366258_A = 0;
static idx_t A366258_N = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n > A366258_N || A366258_A == 0) {
        idx_t N = n < 1024 ? 1024 : n;
        if (A366258_A) mem_free(A366258_A);
        seq_t *A = mem_new(seq_t, (size_t)N + 1);
        seq_t *acc = mem_new(seq_t, (size_t)N + 1);
        seq_t *f = mem_new(seq_t, (size_t)N + 1);
        for (idx_t k = 1; k <= N; ++k) f[k] = (seq_t)A366258_f(k);
        for (idx_t d = 1; d <= N; ++d) {
            if (d == 1) A[d] = 1;
            else A[d] = -acc[d];
            for (idx_t m = 2 * d, q = 2; m <= N; m += d, ++q)
                acc[m] += f[q] * A[d];
        }
        mem_free(acc);
        mem_free(f);
        A366258_A = A;
        A366258_N = N;
    }
    return A366258_A[n];
}
