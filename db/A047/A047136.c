/*
 * A047136  a(n) = T(n,n+1), array T as in A047130.
 * https://oeis.org/A047136
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n+1,n) where T(h,k) counts up/right lattice paths from
 *            (0,0) to (h,k) in which no up-step crosses the line y = 3x/4
 *            (array T as in A047130): T(0,k) = 1; T(i,j) = T(i,j-1) + [4i <=
 *            3j or 4i >= 3j+4] * T(i-1,j). Computed by dynamic programming
 *            over the grid
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 1;          /* columns j = 0..n */
    size_t rows = (size_t)n + 1;       /* rows i = 1..n+1 */
    seq_t *dp = mem_new(seq_t, w);
    if (!dp) return (seq_t)0;
    for (size_t j = 0; j < w; ++j) dp[j] = (seq_t)1;   /* row i = 0 */
    for (size_t i = 1; i <= rows; ++i) {
        seq_t prev = 0;
        for (size_t j = 0; j < w; ++j) {
            seq_t val = 0;
            if (j > 0) val = prev;
            if ((4 * i <= 3 * j) || (4 * i >= 3 * j + 4)) val += dp[j];
            dp[j] = val;
            prev = val;
        }
    }
    seq_t result = dp[(size_t)n];
    mem_free(dp);
    return result;
}
