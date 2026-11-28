/*
 * A047129  T(2n,n), array T as in A047120.
 * https://oeis.org/A047129
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n), where T(h,k) is the number of monotone lattice
 *            paths with unit steps right or up from (0,0) to (h,k) that touch
 *            the line y = x/4 only at lattice points. Computed by the DP
 *            T(i,j) = T(i-1,j) + [up-step at x=i from y=j-1 to y=j allowed] *
 *            T(i,j-1), where the up-step is blocked iff i...
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t h = 2 * n, k = n;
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
                bool blocked = (i % 4 != 0) && (i / 4 == j - 1);
                if (!blocked) val += dp[j - 1];
            }
            dp[j] = val;
        }
    }
    seq_t r = dp[k];
    mem_free(dp);
    return r;
}
