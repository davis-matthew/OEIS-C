/*
 * A128334  Binomial transform of A000594.
 * https://oeis.org/A128334
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = Sum_{k=0..n-1} binomial(n-1,k) * A000594(k+1), where
 *            A000594 = coefficients of x*Product_{k>=1}(1-x^k)^24 (Ramanujan
 *            tau)
 * Range:     i8 n <= 2, i16 n <= 7, i32 n <= 21, i64 n <= 49, i128 n <= 111,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A128334_T = 0;
static idx_t A128334_cap = 0;

static void A128334_build(idx_t N) {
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
    if (A128334_T) mem_free(A128334_T);
    A128334_T = R;
    A128334_cap = N;
}

seq_t a(idx_t n) {
    if (n > A128334_cap) {
        idx_t N = 2 * A128334_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A128334_build(N);
    }
    idx_t m = n - 1;
    seq_t c = 1, sum = 0;
    for (idx_t k = 0; k <= m; k++) {
        sum += c * A128334_T[k];
        if (k < m) c = c * (seq_t)(m - k) / (seq_t)(k + 1);
    }
    return sum;
}
