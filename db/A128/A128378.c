/*
 * A128378  Partial sums of A128379.
 * https://oeis.org/A128378
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} binomial(n-k+23,23)*tau(k); i.e. the 24-fold
 *            partial sum of Ramanujan tau, where G.f. of tau is
 *            x*Product_{k>=1}(1-x^k)^24 = x*(Sum_{m>=0} (-1)^m (2m+1)
 *            x^(m(m+1)/2))^8
 * Range:     i8 n <= 4, i16 n <= 10, i32 n <= 31, i64 n <= 31, i128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A128378_P = 0;
static idx_t A128378_cap = 0;

static void A128378_build(idx_t N) {
    seq_t *R = mem_new(seq_t, (size_t)N);
    seq_t *S = mem_new(seq_t, (size_t)N);
    idx_t cnt = 0, m, i, k;
    idx_t *tri;
    idx_t *wt;
    int *neg;
    int step;
    while (cnt * (cnt + 1) / 2 < N) cnt++;
    tri = (idx_t *)malloc(sizeof(idx_t) * (size_t)(cnt + 1));
    wt = (idx_t *)malloc(sizeof(idx_t) * (size_t)(cnt + 1));
    neg = (int *)malloc(sizeof(int) * (size_t)(cnt + 1));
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
    for (step = 0; step < 24; step++) {
        for (i = 1; i < N; i++) R[i] += R[i - 1];
    }
    if (A128378_P) mem_free(A128378_P);
    A128378_P = R;
    A128378_cap = N;
}

seq_t a(idx_t n) {
    if (n > A128378_cap) {
        idx_t N = 2 * A128378_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A128378_build(N);
    }
    return A128378_P[n - 1];
}
