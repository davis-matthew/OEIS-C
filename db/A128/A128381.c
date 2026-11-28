/*
 * A128381  A007318^24 * A000594.
 * https://oeis.org/A128381
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{j=0..n} binomial(n,j) * 24^(n-j) * A000594(j+1)
 *            (24-fold binomial transform of tau(j+1))
 * Range:     i8 n <= 1, i16 n <= 3, i32 n <= 7, i64 n <= 13, i128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *x128_T = 0;
static idx_t x128_cap = 0;

static void x128_build(idx_t N) {
    seq_t *R = mem_new(seq_t, (size_t)N);
    seq_t *S = mem_new(seq_t, (size_t)N);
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
        if (neg[m]) R[tri[m]] -= (seq_t)wt[m];
        else R[tri[m]] += (seq_t)wt[m];
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < N; i++) S[i] = 0;
        for (i = 0; i < N; i++) {
            if (R[i] == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < N; k++) {
                if (neg[k]) S[i + tri[k]] -= R[i] * (seq_t)wt[k];
                else S[i + tri[k]] += R[i] * (seq_t)wt[k];
            }
        }
        { seq_t *t = R; R = S; S = t; }
    }
    free(tri);
    free(wt);
    free(neg);
    mem_free(S);
    if (x128_T) mem_free(x128_T);
    x128_T = R;
    x128_cap = N;
}

/* tau(m), m >= 1 */
static seq_t x128_tau(idx_t m) {
    if (m > x128_cap) {
        idx_t N = 2 * x128_cap;
        if (N < 64) N = 64;
        if (N < m) N = m;
        x128_build(N);
    }
    return x128_T[m - 1];
}

seq_t a(idx_t n) {
    seq_t *p = mem_new(seq_t, (size_t)(n + 1));
    seq_t c = 1, sum = 0;
    idx_t j;
    p[0] = 1;
    for (j = 1; j <= n; j++) p[j] = p[j - 1] * 24;
    for (j = 0; j <= n; j++) {
        sum += c * p[n - j] * x128_tau(j + 1);
        if (j < n) c = c * (seq_t)(n - j) / (seq_t)(j + 1);
    }
    mem_free(p);
    return sum;
}
