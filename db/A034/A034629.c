/*
 * A034629  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 38.
 * https://oeis.org/A034629
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] t^19 - 114*t^13*d + 2052*t^7*d^2 - 3192*t*d^3, t =
 *            sum A004016(k) x^k, d = sum A007332(k) x^k (power series
 *            truncated at x^n)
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

static seq_t *A034629_mul(const seq_t *a, const seq_t *b, idx_t n) {
    seq_t *r = mem_new(seq_t, (size_t)(n + 1));
    for (idx_t i = 0; i <= n; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += a[j] * b[i - j];
        r[i] = s;
    }
    return r;
}

static long long A034629_chi3(uint64_t d) {
    uint64_t r = d % 3;
    if (r == 1) return 1;
    if (r == 2) return -1;
    return 0;
}

seq_t a(idx_t n) {
    idx_t N = n;
    size_t L = (size_t)(N + 1);
    seq_t *t = mem_new(seq_t, L);
    seq_t *h = mem_new(seq_t, L);
    seq_t *d = mem_new(seq_t, L);

    t[0] = 1;
    for (idx_t m = 1; m <= N; m++) {
        long long s = 0;
        for (uint64_t k = 1; k * k <= m; k++) {
            if (m % k == 0) {
                uint64_t e = m / k;
                s += A034629_chi3(k);
                if (e != k) s += A034629_chi3(e);
            }
        }
        t[m] = (seq_t)(long long)s * 6;
    }

    for (idx_t j = 0; j * (j + 1) / 2 <= N; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) <= N; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(long long)(2 * j + 1);
            v *= (seq_t)(long long)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v;
            else h[m] += v;
        }
    }
    d[0] = 0;
    for (idx_t k = 1; k <= N; k++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= k - 1; i++) s += h[i] * h[k - 1 - i];
        d[k] = s;
    }

    seq_t *t2 = A034629_mul(t, t, N);
    seq_t *t4 = A034629_mul(t2, t2, N);
    seq_t *t6 = A034629_mul(t4, t2, N);
    seq_t *t7 = A034629_mul(t6, t, N);
    seq_t *t12 = A034629_mul(t6, t6, N);
    seq_t *t13 = A034629_mul(t12, t, N);
    seq_t *t19 = A034629_mul(t13, t6, N);
    seq_t *d2 = A034629_mul(d, d, N);
    seq_t *d3 = A034629_mul(d2, d, N);
    seq_t *B = A034629_mul(t13, d, N);
    seq_t *C = A034629_mul(t7, d2, N);
    seq_t *D = A034629_mul(t, d3, N);

    seq_t pos = t19[N] + C[N] * 2052;
    seq_t neg = B[N] * 114 + D[N] * 3192;
    seq_t res = pos - neg;

    mem_free(t); mem_free(h); mem_free(d);
    mem_free(t2); mem_free(t4); mem_free(t6); mem_free(t7);
    mem_free(t12); mem_free(t13); mem_free(t19);
    mem_free(d2); mem_free(d3); mem_free(B); mem_free(C); mem_free(D);
    return res;
}
