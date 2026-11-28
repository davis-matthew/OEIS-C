/*
 * A034630  Theta series of extremal 3-modular even lattice in dimension 40.
 * https://oeis.org/A034630
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] ( t^20 - 120*t^14*d + 2520*t^8*d^2 - 3360*t^2*d^3
 *            ), t = sum A004016(k) x^k, d = sum A007332(k) x^k
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 6, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A034630_mul(const seq_t *a, const seq_t *b, idx_t N) {
    seq_t *r = mem_new(seq_t, (size_t)(N + 1));
    for (idx_t i = 0; i <= N; i++) {
        if (a[i] == 0) continue;
        for (idx_t j = 0; i + j <= N; j++) {
            r[i + j] += a[i] * b[j];
        }
    }
    return r;
}

seq_t a(idx_t n) {
    idx_t N = n;
    size_t L = (size_t)(N + 1);
    /* t = theta series of A2 */
    long long *cnt = (long long *)malloc(sizeof(long long) * L);
    for (size_t i = 0; i < L; i++) cnt[i] = 0;
    for (idx_t k = 1; k <= N; k++) {
        long long c = (k % 3 == 1) ? 1 : ((k % 3 == 2) ? -1 : 0);
        if (c == 0) continue;
        for (idx_t m = k; m <= N; m += k) cnt[m] += c;
    }
    seq_t *t = mem_new(seq_t, L);
    t[0] = 1;
    for (idx_t m = 1; m <= N; m++) {
        long long v = 6 * cnt[m];
        if (v >= 0) t[m] = (seq_t)v;
        else { t[m] = (seq_t)(-v); t[m] = (seq_t)0 - t[m]; }
    }
    free(cnt);
    /* h = P(x)^3 P(x^3)^3 */
    seq_t *h = mem_new(seq_t, L);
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
    /* d = x * h^2 */
    seq_t *d = mem_new(seq_t, L);
    for (idx_t k = 1; k <= N; k++) {
        idx_t m = k - 1;
        seq_t s = 0;
        for (idx_t i = 0; i <= m; i++) s += h[i] * h[m - i];
        d[k] = s;
    }
    seq_t *t2 = A034630_mul(t, t, N);
    seq_t *t4 = A034630_mul(t2, t2, N);
    seq_t *t8 = A034630_mul(t4, t4, N);
    seq_t *t6 = A034630_mul(t4, t2, N);
    seq_t *t14 = A034630_mul(t8, t6, N);
    seq_t *d2 = A034630_mul(d, d, N);
    seq_t *d3 = A034630_mul(d2, d, N);

    seq_t t20 = 0, s1 = 0, s2 = 0, s3 = 0;
    for (idx_t i = 0; i <= N; i++) {
        t20 += t14[i] * t6[N - i];
        s1 += t14[i] * d[N - i];
        s2 += t8[i] * d2[N - i];
        s3 += t2[i] * d3[N - i];
    }
    seq_t res = t20 + (seq_t)2520 * s2;
    res -= (seq_t)120 * s1;
    res -= (seq_t)3360 * s3;

    mem_free(t); mem_free(h); mem_free(d); mem_free(t2); mem_free(t4);
    mem_free(t8); mem_free(t6); mem_free(t14); mem_free(d2); mem_free(d3);
    return res;
}
