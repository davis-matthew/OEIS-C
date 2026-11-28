/*
 * A047133  T(n,n-1), array T as in A047130.
 * https://oeis.org/A047133
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n-1,n) in the lattice-path DP of A047130's validated *
 *            implementation (the up-index first). With the up-steps counted
 *            by i and the * right-steps by j, D(0,0) = 1 and * D(i,j) =
 *            D(i,j-1) + [4i <= 3j or 4i >= 3j+4] * D(i-1,j); * then a(n) =
 *            D(n-1, n)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 19, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t H = (size_t)(n - 1);   /* i in 0..n-1 */
    size_t W = (size_t)n + 1;     /* j in 0..n   */
    seq_t *dp = mem_new(seq_t, (H + 1) * W);
    if (!dp) return (seq_t)0;
    for (size_t i = 0; i <= H; ++i) {
        for (size_t j = 0; j < W; ++j) {
            size_t idx = i * W + j;
            if (i == 0 && j == 0) {
                dp[idx] = (seq_t)1;
                continue;
            }
            seq_t val = 0;
            if (j > 0) val += dp[idx - 1];
            if (i > 0) {
                if (4 * i <= 3 * j || 4 * i >= 3 * j + 4)
                    val += dp[idx - W];
            }
            dp[idx] = val;
        }
    }
    seq_t result = dp[H * W + (W - 1)];
    mem_free(dp);
    return result;
}
