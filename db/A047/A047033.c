/*
 * A047033  T(n,n-1), array T as in A047030.
 * https://oeis.org/A047033
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-1) in A047030: number of lattice paths (unit steps
 *            right/up) from (0,0) to (n,n-1) staying strictly above the line
 *            y=x/4 for x>0; computed by DP over columns
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 18, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    idx_t k = n - 1;
    seq_t *dp = mem_new(seq_t, (size_t)(k + 1));
    for (idx_t y = 0; y <= k; ++y) dp[y] = (seq_t)1;
    for (idx_t x = 1; x <= n; ++x) {
        for (idx_t y = 0; y <= k; ++y) {
            if (4 * y > x) {
                seq_t v = dp[y];
                if (y > 0) v += dp[y - 1];
                dp[y] = v;
            } else {
                dp[y] = (seq_t)0;
            }
        }
    }
    seq_t r = dp[k];
    mem_free(dp);
    return r;
}
