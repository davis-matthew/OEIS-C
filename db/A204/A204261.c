/*
 * A204261  Permanent of the n-th principal submatrix of A204260.
 * https://oeis.org/A204261
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) =
 *            ceiling(i*j/(i+j)), 1<=i,j<=n (A204260 read as a symmetric
 *            matrix); computed by subset DP over columns
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 14, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static unsigned long long A204261_f(unsigned long long i, unsigned long long j)
{
    unsigned long long s = i + j;
    return (i * j + s - 1) / s;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    unsigned nn = (unsigned)n;
    unsigned long long size = 1ULL << nn;
    seq_t *dp = mem_new(seq_t, (size_t)size);
    dp[0] = 1;
    for (unsigned long long mask = 0; mask + 1 < size; mask++) {
        unsigned r = 0;
        unsigned long long m = mask;
        while (m) { r += (unsigned)(m & 1ULL); m >>= 1; }
        if (r >= nn) continue;
        seq_t cur = dp[mask];
        if (cur == 0) continue;
        for (unsigned j = 0; j < nn; j++) {
            if (mask & (1ULL << j)) continue;
            unsigned long long w = A204261_f((unsigned long long)r + 1, (unsigned long long)j + 1);
            dp[mask | (1ULL << j)] += cur * (seq_t)w;
        }
    }
    seq_t res = dp[size - 1];
    mem_free(dp);
    return res;
}
