/*
 * A126841  Ramanujan numbers (A000594) read mod 11^3.
 * https://oeis.org/A126841
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000594(n) mod 11^3 = 1331, where G.f. of A000594: x *
 *            Product_{k>=1} (1 - x^k)^24 = x * (Sum_{m>=0} (-1)^m (2m+1)
 *            x^(m(m+1)/2))^8, computed with all coefficients reduced mod 1331
 * Range:     u8 n <= 1, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t *A126841_T = 0;
static idx_t A126841_cap = 0;

static void A126841_build(idx_t N) {
    const long long MOD = 1331;
    size_t len = (size_t)N;
    uint32_t *R = (uint32_t *)calloc(len, sizeof(uint32_t));
    uint32_t *S = (uint32_t *)calloc(len, sizeof(uint32_t));
    size_t cnt = 0, m, i, k;
    int step;
    size_t *tri;
    long long *wt; /* signed weight reduced to [0, MOD) */
    while ((idx_t)cnt * ((idx_t)cnt + 1) / 2 < N) cnt++;
    tri = (size_t *)malloc(sizeof(size_t) * (cnt + 1));
    wt = (long long *)malloc(sizeof(long long) * (cnt + 1));
    for (m = 0; m < cnt; m++) {
        long long w = (long long)((2 * m + 1) % MOD);
        tri[m] = m * (m + 1) / 2;
        wt[m] = (m & 1) ? (MOD - w) % MOD : w;
        R[tri[m]] = (uint32_t)((R[tri[m]] + wt[m]) % MOD);
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < len; i++) S[i] = 0;
        for (i = 0; i < len; i++) {
            long long r = R[i];
            if (r == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < len; k++) {
                size_t j = i + tri[k];
                S[j] = (uint32_t)((S[j] + r * wt[k]) % MOD);
            }
        }
        { uint32_t *t = R; R = S; S = t; }
    }
    free(tri);
    free(wt);
    free(S);
    if (A126841_T) free(A126841_T);
    A126841_T = R;
    A126841_cap = N;
}

seq_t a(idx_t n) {
    if (n > A126841_cap) {
        idx_t N = 2 * A126841_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A126841_build(N);
    }
    return (seq_t)A126841_T[n - 1];
}
