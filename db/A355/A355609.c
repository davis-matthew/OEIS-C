/*
 * A355609  Square array T(n,k), n>=0, k>=0, read by antidiagonals, where
 *          column k is the expansion of e.g.f. (1 - x)^(-x^k).
 * https://oeis.org/A355609
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=0..floor(n/(k+1))} |Stirling1(n-kj, j)| n!/(n-kj)!; antidiagonal s lists T(i, s-i)
 * Range:     u8 n <= 26, u16 n <= 53, u32 n <= 103, u64 n <= 251,
 *            u128 n <= 664, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* unsigned Stirling numbers of the first kind by their additive recurrence (exact mod 2^w) */
static seq_t *S1 = NULL;
static uint64_t R = 0;

static seq_t s1(uint64_t n, uint64_t k)
{
    if (k > n) return 0;
    if (n > R || !S1) {
        uint64_t NR = R ? R : 64;
        while (NR < n) NR *= 2;
        mem_free(S1);
        S1 = mem_new(seq_t, (NR + 1) * (NR + 1));
        S1[0] = 1;
        for (uint64_t i = 1; i <= NR; i++)
            for (uint64_t j = 1; j <= i; j++)
                S1[i * (NR + 1) + j] = (seq_t)(i - 1) * S1[(i - 1) * (NR + 1) + j] + S1[(i - 1) * (NR + 1) + j - 1];
        R = NR;
    }
    return S1[n * (R + 1) + k];
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    uint64_t n = N - s * (s + 1) / 2, k = s - n;
    if (n == 0) return 1;
    seq_t r = 0;
    for (uint64_t j = 0; j * (k + 1) <= n; j++) {
        uint64_t m = n - k * j;
        seq_t f = 1;
        for (uint64_t i = m + 1; i <= n; i++) f *= (seq_t)i;            /* n!/(n-kj)! */
        r += s1(m, j) * f;
    }
    return r;
}
