/*
 * A034655  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 90.
 * https://oeis.org/A034655
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [q^n] ( t^45 - 270*t^39*d + 25920*t^33*d^2 -
 *            1060560*t^27*d^3 + 17454690*t^21*d^4 - 89751564*t^15*d^5 +
 *            78903720*t^9*d^6 - 88121520*t^3*d^7 ), t = A004016 g.f., d =
 *            A007332 g.f.; computed as t^3 * Sum_j c_j (t^6)^(7-j) d^j by
 *            Horner on truncated power series
 * Range:     u8 n <= 7, u16 n <= 7, u32 n <= 7, u64 n <= 12, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A034655_mul(const seq_t *p, const seq_t *q, idx_t N) {
    seq_t *r = mem_new(seq_t, (size_t)(N + 1));
    for (idx_t i = 0; i <= N; i++) {
        seq_t s = 0;
        for (idx_t k = 0; k <= i; k++) s += p[k] * q[i - k];
        r[i] = s;
    }
    return r;
}

static long long A034655_chi3(uint64_t d) {
    uint64_t r = d % 3;
    if (r == 1) return 1;
    if (r == 2) return -1;
    return 0;
}

static seq_t *A034655_theta(idx_t N) {
    seq_t *t = mem_new(seq_t, (size_t)(N + 1));
    t[0] = 1;
    for (idx_t n = 1; n <= N; n++) {
        long long s = 0;
        for (uint64_t d = 1; d * d <= n; d++) {
            if (n % d == 0) {
                uint64_t e = n / d;
                s += A034655_chi3(d);
                if (e != d) s += A034655_chi3(e);
            }
        }
        t[n] = (seq_t)(unsigned long long)s * 6;
    }
    return t;
}

static seq_t *A034655_cusp(idx_t N) {
    seq_t *h = mem_new(seq_t, (size_t)(N + 1));
    for (idx_t j = 0; j * (j + 1) / 2 <= N; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) <= N; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t t = (seq_t)(unsigned long long)(2 * j + 1);
            t *= (seq_t)(unsigned long long)(2 * k + 1);
            if ((j + k) & 1) h[m] -= t;
            else h[m] += t;
        }
    }
    seq_t *d = mem_new(seq_t, (size_t)(N + 1));
    for (idx_t n = 1; n <= N; n++) {
        idx_t m = n - 1;
        seq_t s = 0;
        for (idx_t i = 0; i <= m; i++) s += h[i] * h[m - i];
        d[n] = s;
    }
    mem_free(h);
    return d;
}

seq_t a(idx_t n) {
    static const unsigned long long c[8] = {1ULL, 270ULL, 25920ULL, 1060560ULL,
        17454690ULL, 89751564ULL, 78903720ULL, 88121520ULL};
    idx_t N = n;
    seq_t *t = A034655_theta(N);
    seq_t *d = A034655_cusp(N);
    seq_t *t2 = A034655_mul(t, t, N);
    seq_t *t3 = A034655_mul(t2, t, N);
    seq_t *u = A034655_mul(t3, t3, N);
    seq_t *R = mem_new(seq_t, (size_t)(N + 1));
    seq_t *Dp = mem_new(seq_t, (size_t)(N + 1));
    R[0] = 1;
    Dp[0] = 1;
    for (int j = 1; j <= 7; j++) {
        seq_t *nr = A034655_mul(R, u, N);
        mem_free(R);
        R = nr;
        seq_t *nd = A034655_mul(Dp, d, N);
        mem_free(Dp);
        Dp = nd;
        seq_t cj = (seq_t)c[j];
        for (idx_t i = 0; i <= N; i++) {
            if (j & 1) R[i] -= cj * Dp[i];
            else R[i] += cj * Dp[i];
        }
    }
    seq_t res = 0;
    for (idx_t k = 0; k <= N; k++) res += R[k] * t3[N - k];
    mem_free(t); mem_free(d); mem_free(t2); mem_free(t3);
    mem_free(u); mem_free(R); mem_free(Dp);
    return res;
}
