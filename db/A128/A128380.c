/*
 * A128380  A097806^24 * A000594.
 * https://oeis.org/A128380
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{j=0..24} binomial(24,j) * tau(n-j), where tau =
 *            A000594 (Ramanujan tau, tau(m)=0 for m<1); i.e. (1+x)^24 applied
 *            to A000594
 * Range:     i8 n <= 4, i16 n <= 8, i32 n <= 20, i64 n <= 28, i128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A128380_T = 0;
static idx_t A128380_cap = 0;

static void A128380_build(idx_t N) {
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
    if (A128380_T) mem_free(A128380_T);
    A128380_T = R;
    A128380_cap = N;
}

static seq_t A128380_tau(idx_t n) {
    if (n > A128380_cap) {
        idx_t N = 2 * A128380_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A128380_build(N);
    }
    return A128380_T[n - 1];
}

seq_t a(idx_t n) {
    long long c = 1;
    seq_t sum = 0;
    idx_t j;
    for (j = 0; j <= 24; j++) {
        if (n > j) {
            sum += (seq_t)c * A128380_tau(n - j);
        }
        c = c * (long long)(24 - j) / (long long)(j + 1);
    }
    return sum;
}
