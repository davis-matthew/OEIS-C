/*
 * A299163  a(n) = A000594(n) mod (n+1).
 * https://oeis.org/A299163
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000594(n) mod (n+1), with the nonnegative residue;
 *            A000594(n) is the coefficient of x^(n-1) in (Sum_{k>=0} (-1)^k
 *            (2k+1) x^(k(k+1)/2))^8, computed with all coefficients reduced
 *            mod n+1
 * Range:     u8 n <= 287, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    idx_t m = n + 1;
    idx_t N = n;
    idx_t cnt = 0, k, i, step;
    while (cnt * (cnt + 1) / 2 < N) cnt++;
    idx_t *tri = (idx_t *)malloc(sizeof(idx_t) * (cnt + 1));
    idx_t *wt = (idx_t *)malloc(sizeof(idx_t) * (cnt + 1));
    int *neg = (int *)malloc(sizeof(int) * (cnt + 1));
    idx_t *R = (idx_t *)calloc((size_t)N, sizeof(idx_t));
    idx_t *S = (idx_t *)calloc((size_t)N, sizeof(idx_t));
    for (k = 0; k < cnt; k++) {
        tri[k] = k * (k + 1) / 2;
        wt[k] = (2 * k + 1) % m;
        neg[k] = (int)(k & 1);
        if (neg[k]) R[tri[k]] = (R[tri[k]] + m - wt[k]) % m;
        else R[tri[k]] = (R[tri[k]] + wt[k]) % m;
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < N; i++) S[i] = 0;
        for (i = 0; i < N; i++) {
            if (R[i] == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < N; k++) {
                idx_t p = (R[i] * wt[k]) % m;
                idx_t j = i + tri[k];
                if (neg[k]) S[j] = (S[j] + m - p) % m;
                else S[j] = (S[j] + p) % m;
            }
        }
        idx_t *t = R; R = S; S = t;
    }
    idx_t res = R[N - 1] % m;
    free(tri);
    free(wt);
    free(neg);
    free(R);
    free(S);
    return (seq_t)res;
}
