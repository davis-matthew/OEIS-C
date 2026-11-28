/*
 * A022618  Expansion of Product_{m>=1} (1+q^m)^(-23).
 * https://oeis.org/A022618
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = [q^n] Product_{m>=1} (1+q^m)^(-23) * = [q^n]
 *            (E(q)/E(q^2))^23, where E(q) = Product_{m>=1} (1-q^m). *
 *            Arbitrary precision: B = E(q)^23 and D = E(q)^(-23) are built
 *            with the * J.C.P. Miller power recurrence over the sparse
 *            pentagonal series * (n*g(n) = Sum_{j=1..n} ((alpha+1)*j -
 *            n)*e(j)*g(...
 * Range:     i8 n <= 1, i16 n <= 4, i32 n <= 16, i64 n <= 60, i128 n <= 228,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

#ifdef __cplusplus

static seq_t *A022618_B = 0;   /* E(q)^23     */
static idx_t A022618_nB = 0;
static seq_t *A022618_D = 0;   /* E(q)^(-23)  */
static idx_t A022618_nD = 0;

/* coefficients of f = E(q)^alpha for indices [have, N] */
static seq_t *A022618_extend(seq_t *g, idx_t *have, idx_t N, long long alpha) {
    if (N < *have) return g;
    if (g == 0) g = mem_new(seq_t, N + 1);
    else g = mem_resize(seq_t, g, N + 1);
    for (idx_t n = *have; n <= N; ++n) {
        if (n == 0) { g[0] = 1; continue; }
        seq_t sum = 0;
        for (idx_t k = 1;; ++k) {
            idx_t j1 = k * (3 * k - 1) / 2;
            if (j1 > n) break;
            idx_t j2 = k * (3 * k + 1) / 2;
            bool neg = (k & 1) != 0;
            {
                seq_t c = (seq_t)(alpha + 1) * (seq_t)j1 - (seq_t)n;
                seq_t t = c * g[n - j1];
                if (neg) sum -= t; else sum += t;
            }
            if (j2 <= n) {
                seq_t c = (seq_t)(alpha + 1) * (seq_t)j2 - (seq_t)n;
                seq_t t = c * g[n - j2];
                if (neg) sum -= t; else sum += t;
            }
        }
        g[n] = sum / (seq_t)n;
    }
    *have = N + 1;
    return g;
}

seq_t a(idx_t n) {
    A022618_B = A022618_extend(A022618_B, &A022618_nB, n, 23);
    A022618_D = A022618_extend(A022618_D, &A022618_nD, n / 2, -23);
    seq_t r = 0;
    for (idx_t k = 0; 2 * k <= n; ++k)
        r += A022618_D[k] * A022618_B[n - 2 * k];
    return r;
}

#else

static seq_t *A022618_G = 0;
static idx_t A022618_cnt = 0;

seq_t a(idx_t n) {
    if (n >= A022618_cnt) {
        idx_t N = n + 1;
        seq_t *g = mem_new(seq_t, N);
        g[0] = 1;
        for (idx_t m = 1; m < N; m += 2) {
            for (int p = 0; p < 23; ++p) {
                for (idx_t i = N - 1; i >= m; --i) {
                    g[i] += g[i - m];
                    if (i == m) break;
                }
            }
        }
        if (A022618_G) mem_free(A022618_G);
        A022618_G = g;
        A022618_cnt = N;
    }
    seq_t v = A022618_G[n];
    return (n & 1) ? -v : v;
}

#endif
