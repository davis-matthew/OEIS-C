/*
 * A047038  T(n,n+3), array T as in A047030.
 * https://oeis.org/A047038
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+3) in array A047030, the number of up/right lattice
 *            paths from (0,0) to (n,n+3) where no step touches y=x/4 except
 *            at x=0 or x=n; computed by dynamic programming on the grid
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t H = n, K = n + 3;
    idx_t W = K + 1;
    seq_t *dp = mem_new(seq_t, (H + 1) * W);

    dp[0] = (seq_t)1;
    for (idx_t x = 0; x <= H; ++x) {
        for (idx_t y = 0; y <= K; ++y) {
            if (x == 0 && y == 0)
                continue;
            seq_t val = 0;
            if (x > 0) {
                idx_t lx = x - 1, ly = y;
                bool ok = !(((lx != 0) || (ly != 0)) && (4 * ly == lx));
                if (ok)
                    val += dp[lx * W + ly];
            }
            if (y > 0) {
                idx_t bx = x, by = y - 1;
                bool ok = !(((bx != 0) || (by != 0)) && (4 * by == bx));
                if (ok) {
                    if (!(x >= 4 * by + 1 && x <= 4 * by + 3))
                        val += dp[bx * W + by];
                }
            }
            dp[x * W + y] = val;
        }
    }
    seq_t r = dp[H * W + K];
    mem_free(dp);
    return r;
}
