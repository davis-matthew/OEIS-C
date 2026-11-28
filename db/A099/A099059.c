/*
 * A099059  The odd bisection of A000594.
 * https://oeis.org/A099059
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A000594(2*n+1), where A000594(k) = coefficient of x^(k-1)
 *            in (Sum_{m>=0} (-1)^m (2m+1) x^(m(m+1)/2))^8
 * Range:     i8 n <= 0, i16 n <= 3, i32 n <= 22, i64 n <= 1280,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A099059_T = 0;
static idx_t A099059_cap = 0;

static void A099059_build(idx_t N) {
    seq_t *R = mem_new(seq_t, (size_t)N);
    seq_t *S = mem_new(seq_t, (size_t)N);
    idx_t cnt = 0, m, i, k;
    idx_t *tri;
    seq_t *wt;
    int step;
    while (cnt * (cnt + 1) / 2 < N) cnt++;
    tri = (idx_t *)malloc(sizeof(idx_t) * (size_t)(cnt + 1));
    wt = mem_new(seq_t, (size_t)(cnt + 1));
    for (m = 0; m < cnt; m++) {
        tri[m] = m * (m + 1) / 2;
        wt[m] = (seq_t)(2 * m + 1);
        if (m & 1) wt[m] = -wt[m];
        R[tri[m]] += wt[m];
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < N; i++) S[i] = 0;
        for (i = 0; i < N; i++) {
            if (R[i] == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < N; k++) {
                S[i + tri[k]] += R[i] * wt[k];
            }
        }
        { seq_t *t = R; R = S; S = t; }
    }
    free(tri);
    mem_free(wt);
    mem_free(S);
    if (A099059_T) mem_free(A099059_T);
    A099059_T = R;
    A099059_cap = N;
}

seq_t a(idx_t n) {
    idx_t need = 2 * n + 1; /* number of coefficients: indices 0..2n */
    if (need > A099059_cap) {
        idx_t N = 2 * A099059_cap;
        if (N < 64) N = 64;
        if (N < need) N = need;
        A099059_build(N);
    }
    return A099059_T[2 * n];
}
