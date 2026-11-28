/*
 * A128377  Inverse binomial transform of A000594 (assuming offset 0 in both
 *          sequences).
 * https://oeis.org/A128377
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n-1} (-1)^(n-1-k) * binomial(n-1,k) *
 *            A000594(k+1), i.e. A007318^(-1) * A000594
 * Range:     i8 n <= 2, i16 n <= 5, i32 n <= 16, i64 n <= 25, i128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A000594_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *a594_T = 0;
static idx_t a594_cap = 0;

static void a594_build(idx_t N) {
    seq_t *R = A000594_alloc_zero(N);
    seq_t *S = A000594_alloc_zero(N);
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
    if (a594_T) mem_free(a594_T);
    mem_free(S);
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

seq_t a(idx_t n) {
    idx_t m = n - 1;
    seq_t total = 0;
    seq_t c = 1; /* binomial(m,k) */
    A000594_a(n); /* ensure table covers 1..n */
    for (idx_t k = 0; k <= m; k++) {
        seq_t term = c * A000594_a(k + 1);
        if (((m - k) & 1) != 0) total -= term;
        else total += term;
        if (k < m) c = c * (seq_t)(m - k) / (seq_t)(k + 1);
    }
    return total;
}
