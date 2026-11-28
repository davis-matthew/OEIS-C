/*
 * A128391  A054523^24 * A000594.
 * https://oeis.org/A128391
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, mult
 * Formula:   a(n) = (phi^{*24} * tau)(n), Dirichlet convolution of phi
 *            (A000010) with itself 24 times and then with Ramanujan tau
 *            (A000594); multiplicative. Computed over the divisors of n
 * Range:     i8 n <= 2, i16 n <= 7, i32 n <= 46, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem, totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/totient.h"

static seq_t *A128391_T = 0;
static idx_t A128391_cap = 0;

static void A128391_build(idx_t N)
{
    seq_t *R = mem_new(seq_t, (size_t)N);
    seq_t *S = mem_new(seq_t, (size_t)N);
    idx_t cnt = 0, m, i, k;
    while (cnt * (cnt + 1) / 2 < N) cnt++;
    idx_t *tri = (idx_t *)malloc(sizeof(idx_t) * (size_t)(cnt + 1));
    seq_t *wt = mem_new(seq_t, (size_t)(cnt + 1));
    for (m = 0; m < cnt; m++) {
        tri[m] = m * (m + 1) / 2;
        wt[m] = ((m & 1) ? -(seq_t)(2 * m + 1) : (seq_t)(2 * m + 1));
        R[(size_t)tri[m]] += wt[m];
    }
    for (int step = 0; step < 7; step++) {
        for (i = 0; i < N; i++) S[(size_t)i] = 0;
        for (i = 0; i < N; i++) {
            if (R[(size_t)i] == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < N; k++)
                S[(size_t)(i + tri[k])] += R[(size_t)i] * wt[(size_t)k];
        }
        seq_t *t = R; R = S; S = t;
    }
    free(tri);
    mem_free(wt);
    mem_free(S);
    if (A128391_T) mem_free(A128391_T);
    A128391_T = R;
    A128391_cap = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A128391_cap) {
        idx_t N = 2 * A128391_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A128391_build(N);
    }
    /* divisors of n */
    size_t D = 0, capd = 16;
    idx_t *ds = (idx_t *)malloc(sizeof(idx_t) * capd);
    for (idx_t d = 1; d <= n; d++) {
        if (n % d == 0) {
            if (D == capd) {
                capd *= 2;
                ds = (idx_t *)realloc(ds, sizeof(idx_t) * capd);
            }
            ds[D++] = d;
        }
    }
    seq_t *h = mem_new(seq_t, D);
    seq_t *g = mem_new(seq_t, D);
    seq_t *ph = mem_new(seq_t, D * D);
    for (size_t i = 0; i < D; i++) {
        h[i] = A128391_T[(size_t)(ds[i] - 1)];
        for (size_t j = 0; j <= i; j++)
            if (ds[i] % ds[j] == 0)
                ph[i * D + j] = totient(ds[i] / ds[j]);
    }
    for (int it = 0; it < 24; it++) {
        for (size_t i = 0; i < D; i++) {
            seq_t s = 0;
            for (size_t j = 0; j <= i; j++)
                if (ds[i] % ds[j] == 0)
                    s += ph[i * D + j] * h[j];
            g[i] = s;
        }
        seq_t *t = h; h = g; g = t;
    }
    seq_t res = h[D - 1];
    mem_free(h);
    mem_free(g);
    mem_free(ph);
    free(ds);
    return res;
}
