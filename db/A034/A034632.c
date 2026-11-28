/*
 * A034632  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 44.
 * https://oeis.org/A034632
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] t^22 - 132*t^16*d + 3564*t^10*d^2 - 8448*t^4*d^3, t
 *            = A004016 g.f. (1+6x+...), d = A007332 g.f. (x-6x^2+...);
 *            truncated power series arithmetic
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 6, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A034632_mul(const seq_t *p, const seq_t *q, size_t N) {
    seq_t *r = mem_new(seq_t, N + 1);
    for (size_t i = 0; i <= N; i++) {
        seq_t s = 0;
        for (size_t j = 0; j <= i; j++) s += p[j] * q[i - j];
        r[i] = s;
    }
    return r;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *t = mem_new(seq_t, N + 1);
    seq_t *h = mem_new(seq_t, N + 1);
    seq_t *d = mem_new(seq_t, N + 1);

    t[0] = 1;
    for (size_t dd = 1; dd <= N; dd++) {
        size_t r = dd % 3;
        if (r == 0) continue;
        for (size_t m = dd; m <= N; m += dd) {
            if (r == 1) t[m] += 6;
            else t[m] -= 6;
        }
    }

    for (size_t j = 0; j * (j + 1) / 2 <= N; j++) {
        size_t tj = j * (j + 1) / 2;
        for (size_t k = 0; tj + 3 * (k * (k + 1) / 2) <= N; k++) {
            size_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(2 * j + 1) * (seq_t)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v;
            else h[m] += v;
        }
    }
    for (size_t k = 1; k <= N; k++) {
        seq_t s = 0;
        for (size_t i = 0; i <= k - 1; i++) s += h[i] * h[k - 1 - i];
        d[k] = s;
    }

    seq_t *t2 = A034632_mul(t, t, N);
    seq_t *t4 = A034632_mul(t2, t2, N);
    seq_t *t6 = A034632_mul(t4, t2, N);
    seq_t *t10 = A034632_mul(t6, t4, N);
    seq_t *t16 = A034632_mul(t10, t6, N);
    seq_t *t22 = A034632_mul(t16, t6, N);
    seq_t *d2 = A034632_mul(d, d, N);
    seq_t *d3 = A034632_mul(d2, d, N);
    seq_t *B = A034632_mul(t16, d, N);
    seq_t *C = A034632_mul(t10, d2, N);
    seq_t *D = A034632_mul(t4, d3, N);

    seq_t res = t22[N];
    res -= (seq_t)132 * B[N];
    res += (seq_t)3564 * C[N];
    res -= (seq_t)8448 * D[N];

    mem_free(t); mem_free(h); mem_free(d);
    mem_free(t2); mem_free(t4); mem_free(t6); mem_free(t10);
    mem_free(t16); mem_free(t22); mem_free(d2); mem_free(d3);
    mem_free(B); mem_free(C); mem_free(D);
    return res;
}
