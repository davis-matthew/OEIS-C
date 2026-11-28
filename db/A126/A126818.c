/*
 * A126818  Ramanujan numbers (A000594) read mod 256.
 * https://oeis.org/A126818
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000594(n) mod 256, where sum_{n>=1} A000594(n) x^n = x *
 *            Product_{k>=1} (1 - x^k)^24 = x * (Sum_{m>=0} (-1)^m (2m+1)
 *            x^(m(m+1)/2))^8 (Jacobi), computed with wrapping 32-bit
 *            arithmetic and reduced mod 256
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint8_t *A126818_T = 0;
static idx_t A126818_cap = 0;

static void A126818_build(idx_t N) {
    size_t len = (size_t)N;
    uint32_t *R = (uint32_t *)calloc(len, sizeof(uint32_t));
    uint32_t *S = (uint32_t *)calloc(len, sizeof(uint32_t));
    size_t cnt = 0, m, i, k;
    size_t *tri;
    uint32_t *wt;
    int step;
    while (cnt * (cnt + 1) / 2 < len) cnt++;
    tri = (size_t *)malloc(sizeof(size_t) * (cnt + 1));
    wt = (uint32_t *)malloc(sizeof(uint32_t) * (cnt + 1));
    for (m = 0; m < cnt; m++) {
        tri[m] = m * (m + 1) / 2;
        wt[m] = (m & 1) ? (uint32_t)0 - (uint32_t)(2 * m + 1) : (uint32_t)(2 * m + 1);
        R[tri[m]] += wt[m];
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < len; i++) S[i] = 0;
        for (i = 0; i < len; i++) {
            uint32_t r = R[i];
            if (r == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < len; k++)
                S[i + tri[k]] += r * wt[k];
        }
        { uint32_t *t = R; R = S; S = t; }
    }
    if (A126818_T) free(A126818_T);
    A126818_T = (uint8_t *)malloc(len);
    for (i = 0; i < len; i++) A126818_T[i] = (uint8_t)(R[i] & 255u);
    A126818_cap = N;
    free(R);
    free(S);
    free(tri);
    free(wt);
}

seq_t a(idx_t n) {
    if (n > A126818_cap) {
        idx_t N = 2 * A126818_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A126818_build(N);
    }
    return (seq_t)A126818_T[n - 1];
}
