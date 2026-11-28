/*
 * A128382  Inverse Moebius transform operation performed 24 times on A000594:
 *          A051731^24 * A000594.
 * https://oeis.org/A128382
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, mult
 * Formula:   a(n) = Sum_{d|n} A000594(d)*A007...d_24(n/d); Dirichlet g.f. =
 *            (Sum A000594(n)/n^s)*zeta(s)^24; multiplicative, a(p^e) =
 *            Sum_{i=0..e} tau(p^i)*binomial(e-i+23,23)
 * Range:     i8 n <= 2, i16 n <= 7, i32 n <= 46, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A594_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *a594_T = 0;
static idx_t a594_cap = 0;

static void a594_build(idx_t N) {
    seq_t *R = A594_alloc_zero(N);
    seq_t *S = A594_alloc_zero(N);
    idx_t cnt = 0, m, i, k, step;
    idx_t *tri, *wt;
    int *neg;
    while (cnt * (cnt + 1) / 2 < N) cnt++;
    tri = (idx_t *)malloc(sizeof(idx_t) * (cnt + 1));
    wt = (idx_t *)malloc(sizeof(idx_t) * (cnt + 1));
    neg = (int *)malloc(sizeof(int) * (cnt + 1));
    for (m = 0; m < cnt; m++) {
        tri[m] = m * (m + 1) / 2;
        wt[m] = 2 * m + 1;
        neg[m] = (int)(m & 1);
        if (neg[m]) R[tri[m]] -= wt[m];
        else R[tri[m]] += wt[m];
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < N; i++) S[i] = 0;
        for (i = 0; i < N; i++) {
            if (R[i] == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < N; k++) {
                if (neg[k]) S[i + tri[k]] -= R[i] * wt[k];
                else S[i + tri[k]] += R[i] * wt[k];
            }
        }
        { seq_t *t = R; R = S; S = t; }
    }
    free(tri);
    free(wt);
    free(neg);
    mem_free(S);
    if (a594_T) mem_free(a594_T);
    a594_T = R;
    a594_cap = N;
}

static seq_t A000594_a(idx_t n) {
    if (n > a594_cap) {
        idx_t N = 2 * a594_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        a594_build(N);
    }
    return a594_T[n - 1];
}

/* d_24(p^k) = binomial(k+23, 23) */
static seq_t a128382_d24(idx_t k) {
    seq_t r = 1;
    for (idx_t j = 1; j <= k; j++) {
        r = r * (seq_t)(23 + j) / (seq_t)j;
    }
    return r;
}

seq_t a(idx_t n) {
    seq_t result = 1;
    idx_t m = n;
    idx_t p;
    for (p = 2; p * p <= m; p++) {
        if (m % p != 0) continue;
        idx_t e = 0;
        idx_t pe[64];
        pe[0] = 1;
        while (m % p == 0) {
            m /= p;
            e++;
            pe[e] = pe[e - 1] * p;
        }
        seq_t s = 0;
        for (idx_t i = 0; i <= e; i++) {
            s += A000594_a(pe[i]) * a128382_d24(e - i);
        }
        result *= s;
    }
    if (m > 1) {
        /* single prime with exponent 1 */
        seq_t s = A000594_a(1) * a128382_d24(1) + A000594_a(m);
        result *= s;
    }
    return result;
}
