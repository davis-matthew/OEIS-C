/*
 * A079400  p^11 * A000594(p) as p runs through the primes.
 * https://oeis.org/A079400
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = prime(n)^11 * tau(prime(n)), where sum_{k>=1} tau(k) x^k
 *            = x * Product_{k>=1} (1 - x^k)^24 (A000594)
 * Range:     i8 none, i16 none, i32 n <= 2, i64 n <= 6, i128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *t594_T = 0;
static idx_t t594_cap = 0;

static void t594_build(idx_t N) {
    seq_t *R = mem_new(seq_t, (size_t)N);
    seq_t *S = mem_new(seq_t, (size_t)N);
    idx_t cnt = 0, m, i, k, step;
    idx_t *tri;
    idx_t *wt;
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
    if (t594_T) mem_free(t594_T);
    t594_T = R;
    t594_cap = N;
}

static idx_t nthp_find(idx_t n) {
    idx_t limit = 100;
    {
        idx_t k;
        double ln = 1.0, x = (double)n + 2.0;
        /* crude log via repeated scaling */
        double v = x;
        int e = 0;
        while (v > 2.718281828) { v /= 2.718281828; e++; }
        ln = (double)e + (v - 1.0);
        double lnln = 0.0, w = ln;
        int e2 = 0;
        while (w > 2.718281828) { w /= 2.718281828; e2++; }
        lnln = (double)e2 + (w - 1.0);
        k = (idx_t)(x * (ln + lnln)) + 100;
        if (k > limit) limit = k;
    }
    for (;;) {
        unsigned char *c = (unsigned char *)calloc((size_t)limit + 1, 1);
        idx_t i, j, count = 0;
        for (i = 2; i <= limit; i++) {
            if (!c[i]) {
                count++;
                if (count == n) { free(c); return i; }
                for (j = i * i; j <= limit && i <= limit / i; j += i) c[j] = 1;
            }
        }
        free(c);
        limit *= 2;
    }
}

seq_t a(idx_t n) {
    idx_t p = nthp_find(n);
    if (p > t594_cap) {
        idx_t N = 2 * t594_cap;
        if (N < 64) N = 64;
        if (N < p) N = p;
        t594_build(N);
    }
    seq_t r = t594_T[p - 1];
    seq_t pp = (seq_t)p;
    for (int i = 0; i < 11; i++) r *= pp;
    return r;
}
