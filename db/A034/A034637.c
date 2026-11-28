/*
 * A034637  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 54.
 * https://oeis.org/A034637
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. t(x)^27 - 162*t(x)^21*d(x) + 6804*t(x)^15*d(x)^2 -
 *            58968*t(x)^9*d(x)^3 + 10206*t(x)^3*d(x)^4, t = g.f. of A004016,
 *            d = g.f. of A007332; computed by truncated power series
 *            arithmetic
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 6, u64 n <= 15, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A034637_res = NULL;
static idx_t A034637_len = 0;

static seq_t *A034637_mul(const seq_t *p, const seq_t *q, idx_t L) {
    seq_t *r = mem_new(seq_t, (size_t)L);
    for (idx_t i = 0; i < L; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += p[j] * q[i - j];
        r[i] = s;
    }
    return r;
}

static void A034637_build(idx_t L) {
    /* t: theta series of A2 */
    seq_t *t = mem_new(seq_t, (size_t)L);
    seq_t *h = mem_new(seq_t, (size_t)L);
    seq_t *d = mem_new(seq_t, (size_t)L);
    t[0] = 1;
    for (idx_t k = 1; k < L; k++) {
        for (idx_t m = k; m < L; m += k) {
            idx_t r = k % 3;
            if (r == 1) t[m] += 6;
            else if (r == 2) t[m] -= 6;
        }
    }
    /* h = P(x)^3 * P(x^3)^3 */
    for (idx_t j = 0; j * (j + 1) / 2 < L; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < L; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(2 * j + 1);
            v *= (seq_t)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v;
            else h[m] += v;
        }
    }
    /* d = x * h^2 */
    for (idx_t m = 0; m + 1 < L; m++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= m; i++) s += h[i] * h[m - i];
        d[m + 1] = s;
    }
    seq_t *t2 = A034637_mul(t, t, L);
    seq_t *T = A034637_mul(t2, t, L);
    seq_t *S = A034637_mul(T, T, L);
    seq_t *d2 = A034637_mul(d, d, L);
    seq_t *d3 = A034637_mul(d2, d, L);
    seq_t *d4 = A034637_mul(d2, d2, L);
    /* Horner in S */
    seq_t *c = mem_new(seq_t, (size_t)L);
    for (idx_t i = 0; i < L; i++) c[i] = S[i] - (seq_t)162 * d[i];
    seq_t *e = A034637_mul(c, S, L);
    for (idx_t i = 0; i < L; i++) e[i] += (seq_t)6804 * d2[i];
    seq_t *f = A034637_mul(e, S, L);
    for (idx_t i = 0; i < L; i++) f[i] -= (seq_t)58968 * d3[i];
    seq_t *g = A034637_mul(f, S, L);
    for (idx_t i = 0; i < L; i++) g[i] += (seq_t)10206 * d4[i];
    seq_t *res = A034637_mul(g, T, L);

    mem_free(t); mem_free(h); mem_free(d); mem_free(t2); mem_free(T);
    mem_free(S); mem_free(d2); mem_free(d3); mem_free(d4);
    mem_free(c); mem_free(e); mem_free(f); mem_free(g);
    if (A034637_res != NULL) mem_free(A034637_res);
    A034637_res = res;
    A034637_len = L;
}

seq_t a(idx_t n) {
    if (n >= A034637_len) {
        idx_t L = n + 1;
        if (L < 32) L = 32;
        if (L < 2 * A034637_len) L = 2 * A034637_len;
        A034637_build(L);
    }
    return A034637_res[n];
}
