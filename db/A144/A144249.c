/*
 * A144249  Apply partial sum operator twice to A000594.
 * https://oeis.org/A144249
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} (n-k+1)*A000594(k), i.e. partial sums
 *            applied twice to Ramanujan tau; G.f.:
 *            x*Product_{k>=1}(1-x^k)^24/(1-x)^2
 * Range:     i8 n <= 2, i16 n <= 7, i32 n <= 31, i64 n <= 31, i128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A144249_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A000594_T = 0;
static idx_t A000594_cap = 0;

static void A000594_build(idx_t N) {
    seq_t *R = A144249_alloc_zero(N);
    seq_t *S = A144249_alloc_zero(N);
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
    if (A000594_T) mem_free(A000594_T);
    A000594_T = R;
    A000594_cap = N;
}

seq_t a(idx_t n) {
    if (n > A000594_cap) {
        idx_t N = 2 * A000594_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A000594_build(N);
    }
    seq_t s = 0;
    for (idx_t k = 1; k <= n; k++) {
        s += (seq_t)(n - k + 1) * A000594_T[k - 1];
    }
    return s;
}
