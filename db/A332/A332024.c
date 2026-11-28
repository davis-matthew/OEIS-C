/*
 * A332024  Expansion of e.g.f. Product_{k>=1} (1 + x^k/(k!*(1 - x)^k)).
 * https://oeis.org/A332024
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n-1,k-1) * A007837(k) * n!/k!, with
 *            a(0) = 1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 18, u128 n <= 30,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   binomial, gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"
#include "../utils/binomial.h"

static seq_t *A7837_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A7837_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t *A7837_cache = NULL;
static idx_t A7837_len = 0;

static void A7837_build(idx_t N) {
    seq_t *f = A7837_alloc_zero(N + 1);
    seq_t *c = A7837_alloc_zero(N + 1);
    idx_t i, m;
    f[0] = 1;
    for (m = 1; m <= N; m++) {
        c[m] = 1;
        for (i = m + 1; i <= N; i++) {
            uint64_t d = i - m;
            uint64_t g = gcd_u64(i, d);
            seq_t t = c[i - 1] / (seq_t)(d / g);
            c[i] = t * (seq_t)(i / g);
        }
        for (i = N; i >= m; i--) {
            if (f[i - m] != 0)
                f[i] += c[i] * f[i - m];
            if (i == m) break;
        }
    }
    A7837_release(c, N + 1);
    if (A7837_cache) A7837_release(A7837_cache, A7837_len);
    A7837_cache = f;
    A7837_len = N + 1;
}

static seq_t A007837_a(idx_t n) {
    if (n >= A7837_len) {
        idx_t N = n;
        idx_t grow = A7837_len + A7837_len / 2;
        if (grow > N) N = grow;
        if (N < 16) N = 16;
        A7837_build(N);
    }
    return A7837_cache[n];
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    seq_t total = 0;
    seq_t ff = 1; /* n!/k! */
    for (idx_t k = n; k >= 1; k--) {
        seq_t term = binomial(n - 1, k - 1) * A007837_a(k) * ff;
        total += term;
        ff *= (seq_t)k;
    }
    return total;
}
