/*
 * A126831  Ramanujan numbers (A000594) read mod 2187.
 * https://oeis.org/A126831
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = tau(n) mod 2187, where Sum_{n>=1} tau(n) x^n = x *
 *            Product_{k>=1} (1-x^k)^24 = x * (Sum_{m>=0} (-1)^m (2m+1)
 *            x^(m(m+1)/2))^8 (Jacobi); computed by series arithmetic mod 3^7
 * Range:     u8 n <= 1, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *a126831_T = 0;
static uint64_t a126831_cap = 0;

static void a126831_build(uint64_t N) {
    const uint64_t MOD = 2187;
    uint64_t *R = (uint64_t *)calloc((size_t)N, sizeof(uint64_t));
    uint64_t *S = (uint64_t *)calloc((size_t)N, sizeof(uint64_t));
    uint64_t cnt = 0, m, i, k, step;
    uint64_t *tri, *wt;
    while (cnt * (cnt + 1) / 2 < N) cnt++;
    tri = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(cnt + 1));
    wt = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(cnt + 1));
    for (m = 0; m < cnt; m++) {
        uint64_t w = (2 * m + 1) % MOD;
        tri[m] = m * (m + 1) / 2;
        wt[m] = (m & 1) ? (MOD - w) % MOD : w;
        R[tri[m]] = (R[tri[m]] + wt[m]) % MOD;
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < N; i++) S[i] = 0;
        for (i = 0; i < N; i++) {
            if (R[i] == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < N; k++)
                S[i + tri[k]] += R[i] * wt[k];
        }
        for (i = 0; i < N; i++) S[i] %= MOD;
        { uint64_t *t = R; R = S; S = t; }
    }
    free(S);
    free(tri);
    free(wt);
    free(a126831_T);
    a126831_T = R;
    a126831_cap = N;
}

seq_t a(idx_t n) {
    if ((uint64_t)n > a126831_cap) {
        uint64_t N = 2 * a126831_cap;
        if (N < 64) N = 64;
        if (N < (uint64_t)n) N = (uint64_t)n;
        a126831_build(N);
    }
    return (seq_t)a126831_T[n - 1];
}
