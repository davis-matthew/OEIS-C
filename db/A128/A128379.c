/*
 * A128379  A000012^23 * A000594.
 * https://oeis.org/A128379
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{j=1..n} binomial(n-j+22, 22)*tau(j), i.e. 23
 *            partial-sum passes over Ramanujan's tau, where
 *            x*Product_{k>=1}(1-x^k)^24 = x*(Sum_{m>=0} (-1)^m (2m+1)
 *            x^(m(m+1)/2))^8
 * Range:     i8 n <= 4, i16 n <= 11, i32 n <= 30, i64 n <= 32, i128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A128379_res = 0;
static idx_t A128379_cap = 0;

static void A128379_build(idx_t N) {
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
    /* 23 partial-sum passes */
    for (step = 0; step < 23; step++) {
        for (i = 1; i < N; i++) R[i] += R[i - 1];
    }
    if (A128379_res) mem_free(A128379_res);
    A128379_res = R;
    A128379_cap = N;
}

seq_t a(idx_t n) {
    if (n > A128379_cap) {
        idx_t N = 2 * A128379_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A128379_build(N);
    }
    return A128379_res[n - 1];
}
