/*
 * A034633  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 46.
 * https://oeis.org/A034633
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] ( t(x)^23 - 138*t(x)^17*d(x) + 4140*t(x)^11*d(x)^2
 *            - 13800*t(x)^5*d(x)^3 ), t = g.f. of A004016 (1 + 6*Sum_{k>0}
 *            (Sum_{d|k} Kronecker(-3,d)) x^k), d = g.f. of A007332
 *            ((eta(q)*eta(q^3))^6, d(0)=0); computed by truncated power
 *            series products
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 6, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static void mul_trunc(seq_t *r, const seq_t *x, const seq_t *y, idx_t len) {
    for (idx_t i = 0; i < len; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += x[j] * y[i - j];
        r[i] = s;
    }
}

static seq_t A034633_t_coef(idx_t n) {
    if (n == 0) return (seq_t)1;
    long long s = 0;
    for (uint64_t d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            uint64_t e = n / d;
            uint64_t r = d % 3;
            if (r == 1) s++; else if (r == 2) s--;
            if (e != d) {
                r = e % 3;
                if (r == 1) s++; else if (r == 2) s--;
            }
        }
    }
    seq_t v = (seq_t)s;
    return v * 6;
}

seq_t a(idx_t n) {
    idx_t len = n + 1;
    seq_t *t = mem_new(seq_t, (size_t)len);
    seq_t *h = mem_new(seq_t, (size_t)len);
    seq_t *d = mem_new(seq_t, (size_t)len);
    seq_t *cur = mem_new(seq_t, (size_t)len);
    seq_t *tmp = mem_new(seq_t, (size_t)len);
    seq_t *t5 = mem_new(seq_t, (size_t)len);
    seq_t *t11 = mem_new(seq_t, (size_t)len);
    seq_t *t17 = mem_new(seq_t, (size_t)len);
    seq_t *d2 = mem_new(seq_t, (size_t)len);
    seq_t *d3 = mem_new(seq_t, (size_t)len);
    seq_t *tmp2 = mem_new(seq_t, (size_t)len);

    for (idx_t i = 0; i < len; i++) t[i] = A034633_t_coef(i);

    /* h = P(x)^3 * P(x^3)^3 */
    for (idx_t j = 0; j * (j + 1) / 2 < len; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < len; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(2 * j + 1);
            v *= (seq_t)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v; else h[m] += v;
        }
    }
    /* d[m+1] = sum h[i] h[m-i] */
    d[0] = 0;
    for (idx_t m = 0; m + 1 < len; m++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= m; i++) s += h[i] * h[m - i];
        d[m + 1] = s;
    }

    for (idx_t i = 0; i < len; i++) cur[i] = t[i];
    for (int k = 2; k <= 23; k++) {
        mul_trunc(tmp, cur, t, len);
        for (idx_t i = 0; i < len; i++) cur[i] = tmp[i];
        if (k == 5) for (idx_t i = 0; i < len; i++) t5[i] = cur[i];
        if (k == 11) for (idx_t i = 0; i < len; i++) t11[i] = cur[i];
        if (k == 17) for (idx_t i = 0; i < len; i++) t17[i] = cur[i];
    }
    /* cur = t^23 */
    mul_trunc(d2, d, d, len);
    mul_trunc(d3, d2, d, len);

    seq_t res = cur[n];
    seq_t s;

    s = 0;
    for (idx_t i = 0; i <= n; i++) s += t17[i] * d[n - i];
    res -= s * 138;

    s = 0;
    for (idx_t i = 0; i <= n; i++) s += t11[i] * d2[n - i];
    res += s * 4140;

    s = 0;
    for (idx_t i = 0; i <= n; i++) s += t5[i] * d3[n - i];
    res -= s * 13800;

    mem_free(t); mem_free(h); mem_free(d); mem_free(cur); mem_free(tmp);
    mem_free(t5); mem_free(t11); mem_free(t17); mem_free(d2); mem_free(d3);
    mem_free(tmp2);
    return res;
}
