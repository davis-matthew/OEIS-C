/*
 * A144248  Partial sums of A000594.
 * https://oeis.org/A144248
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=1..n} tau(k), where Sum_{k>=1} tau(k) x^k = x *
 *            Product_{j>=1} (1 - x^j)^24, computed via Jacobi's identity
 *            Product (1-x^j)^3 = Sum_{m>=0} (-1)^m (2m+1) x^(m(m+1)/2) raised
 *            to the 8th power
 * Range:     i8 n <= 2, i16 n <= 7, i32 n <= 54, i64 n <= 2283,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A144248_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A144248_P = 0;
static idx_t A144248_cap = 0;

static void A144248_build(idx_t N) {
    seq_t *R = A144248_zero(N);
    seq_t *S = A144248_zero(N);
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
    /* prefix sums in place */
    for (i = 1; i < N; i++) R[i] += R[i - 1];
    mem_free(S);
    if (A144248_P) mem_free(A144248_P);
    A144248_P = R;
    A144248_cap = N;
}

seq_t a(idx_t n) {
    if (n > A144248_cap) {
        idx_t N = 2 * A144248_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A144248_build(N);
    }
    return A144248_P[n - 1];
}
