/*
 * A047127  T(n,n+2), array T as in A047120.
 * https://oeis.org/A047127
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+2), where T(h,k) is the number of up/right lattice
 *            paths from (0,0) to (h,k) that touch the line y = x/4 only at
 *            lattice points. Computed by the DP T(i,j) = T(i-1,j) + [step
 *            (i,j-1)->(i,j) allowed]*T(i,j-1), T(0,0) = 1. The vertical step
 *            at x = i from y = j-1 to y = j is forbidden wh...
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t h = n, k = n + 2;
    seq_t *dp = mem_new(seq_t, (size_t)(k + 1));
    if (!dp) return (seq_t)0;
    for (idx_t i = 0; i <= h; ++i) {
        for (idx_t j = 0; j <= k; ++j) {
            if (i == 0 && j == 0) {
                dp[0] = (seq_t)1;
                continue;
            }
            seq_t val = (seq_t)0;
            if (i > 0) val += dp[j];
            if (j > 0) {
                int allow = 1;
                if (i % 4 != 0 && (i / 4) == j - 1) allow = 0;
                if (allow) val += dp[j - 1];
            }
            dp[j] = val;
        }
    }
    seq_t result = dp[k];
    mem_free(dp);
    return result;
}
