/*
 * A381611  Inverse permutation to A381610.
 * https://oeis.org/A381611
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position of n in A381610; with v = A381607(n) = Sum
 *            t_j*F(2j+2) over base-3 digits t_j of n, a(n) = #{m : A381607(m)
 *            < v} + #{m < n : A381607(m) = v} (counted by knapsack / digit
 *            DP)
 * Range:     u8 n <= 230, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    unsigned long long w[64];
    {
        unsigned long long F[130];
        F[0] = 0; F[1] = 1;
        for (int i = 2; i < 130; ++i) F[i] = F[i-1] + F[i-2];
        for (int k = 0; k < 64; ++k) w[k] = (2*k + 2 < 94) ? F[2*k + 2] : ~0ULL;
    }
    int dg[64];
    int L = 0;
    {
        seq_t m = (seq_t)n;
        while (m > 0) {
            dg[L++] = (int)(m % 3);
            m /= 3;
        }
    }
    unsigned long long v = 0;
    for (int j = 0; j < L; ++j) v += (unsigned long long)dg[j] * w[j];

    int K = 0;
    while (K < 60 && w[K] <= v) ++K;
    int Lmax = L > K ? L : K;
    if (Lmax > 60) Lmax = 60;

    size_t W = (size_t)v + 1;
    unsigned long long *low = (unsigned long long *)calloc((size_t)(Lmax + 1) * W, sizeof(unsigned long long));
    low[0] = 1;
    for (int j = 0; j < Lmax; ++j) {
        unsigned long long *cur = low + (size_t)j * W;
        unsigned long long *nx = low + (size_t)(j + 1) * W;
        for (size_t u = 0; u < W; ++u) {
            unsigned long long s = cur[u];
            if (w[j] <= u) s += cur[u - (size_t)w[j]];
            if (2 * w[j] <= u) s += cur[u - (size_t)(2 * w[j])];
            nx[u] = s;
        }
    }
    unsigned long long idx = 0;
    {
        unsigned long long *tot = low + (size_t)Lmax * W;
        for (size_t u = 0; u < (size_t)v; ++u) idx += tot[u];
    }
    /* rank of n among numbers with value v */
    unsigned long long prefix = 0;
    for (int j = L - 1; j >= 0; --j) {
        for (int d = 0; d < dg[j]; ++d) {
            unsigned long long c = prefix + (unsigned long long)d * w[j];
            if (c <= v) idx += low[(size_t)j * W + (size_t)(v - c)];
        }
        prefix += (unsigned long long)dg[j] * w[j];
    }
    free(low);
    return (seq_t)idx;
}
