/*
 * A034631  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 42.
 * https://oeis.org/A034631
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] t^21 - 126*t^15*d + 3024*t^9*d^2 - 5040*t^3*d^3, t
 *            = g.f. of A004016, d = g.f. of A007332
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 6, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static void th_mul(const seq_t *x, const seq_t *y, seq_t *z, idx_t L) {
    for (idx_t i = 0; i < L; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += x[j] * y[i - j];
        z[i] = s;
    }
}

static seq_t th_coef(const seq_t *x, const seq_t *y, idx_t n) {
    seq_t s = 0;
    for (idx_t j = 0; j <= n; j++) s += x[j] * y[n - j];
    return s;
}

seq_t a(idx_t n) {
    idx_t L = n + 1;
    seq_t *t = mem_new(seq_t, (size_t)L);
    seq_t *d = mem_new(seq_t, (size_t)L);
    seq_t *h = mem_new(seq_t, (size_t)L);
    seq_t *t3 = mem_new(seq_t, (size_t)L);
    seq_t *t6 = mem_new(seq_t, (size_t)L);
    seq_t *t9 = mem_new(seq_t, (size_t)L);
    seq_t *t15 = mem_new(seq_t, (size_t)L);
    seq_t *tmp = mem_new(seq_t, (size_t)L);
    seq_t *d2 = mem_new(seq_t, (size_t)L);
    seq_t *d3 = mem_new(seq_t, (size_t)L);

    /* t: A004016 */
    {
        long long *c = (long long *)malloc(sizeof(long long) * (size_t)L);
        for (idx_t i = 0; i < L; i++) c[i] = 0;
        for (idx_t k = 1; k < L; k++) {
            int r = (int)(k % 3);
            if (r == 0) continue;
            long long v = (r == 1) ? 1 : -1;
            for (idx_t m = k; m < L; m += k) c[m] += v;
        }
        t[0] = 1;
        for (idx_t i = 1; i < L; i++) t[i] = (seq_t)(long long)(6 * c[i]);
        free(c);
    }
    /* h = P(x)^3 P(x^3)^3 ; d[k] = [x^(k-1)] h^2 */
    for (idx_t j = 0; j * (j + 1) / 2 < L; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < L; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(long long)(2 * j + 1);
            v *= (seq_t)(long long)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v; else h[m] += v;
        }
    }
    d[0] = 0;
    for (idx_t k = 1; k < L; k++) {
        seq_t s = 0;
        idx_t m = k - 1;
        for (idx_t i = 0; i <= m; i++) s += h[i] * h[m - i];
        d[k] = s;
    }

    th_mul(t, t, tmp, L);
    th_mul(tmp, t, t3, L);
    th_mul(t3, t3, t6, L);
    th_mul(t6, t3, t9, L);
    th_mul(t9, t6, t15, L);
    seq_t r21 = th_coef(t15, t6, n);
    th_mul(d, d, d2, L);
    th_mul(d2, d, d3, L);

    seq_t res = r21;
    res -= (seq_t)126 * th_coef(t15, d, n);
    res += (seq_t)3024 * th_coef(t9, d2, n);
    res -= (seq_t)5040 * th_coef(t3, d3, n);

    mem_free(t); mem_free(d); mem_free(h); mem_free(t3); mem_free(t6);
    mem_free(t9); mem_free(t15); mem_free(tmp); mem_free(d2); mem_free(d3);
    return res;
}
