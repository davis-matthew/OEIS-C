/*
 * A204233  Permanent of the n-th principal submatrix of A204016.
 * https://oeis.org/A204233
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = max(i mod j, j mod
 *            i), 1<=i,j<=n (A204016 as a symmetric array); computed by DP
 *            over column subsets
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

seq_t a(idx_t n)
{
    int N = (int)n;
    static int A[32][32];
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            int x = i + 1, y = j + 1;
            int m1 = y % x, m2 = x % y;
            A[i][j] = (m1 > m2) ? m1 : m2;
        }
    }
    unsigned long long size = 1ULL << N;
    seq_t *dp = mem_new(seq_t, (size_t)size);
    dp[0] = 1;
    for (unsigned long long mask = 0; mask + 1 < size; mask++) {
        int r = 0;
        unsigned long long t = mask;
        while (t) { r += (int)(t & 1); t >>= 1; }
        if (r >= N) continue;
        if (dp[mask] == 0) continue;
        for (j = 0; j < N; j++) {
            if ((mask >> j) & 1) continue;
            int c = A[r][j];
            if (c == 0) continue;
            dp[mask | (1ULL << j)] += dp[mask] * (seq_t)c;
        }
    }
    seq_t res = dp[size - 1];
    mem_free(dp);
    return res;
}
