/*
 * A047134  T(n,n-2), array T as in A047130.
 * https://oeis.org/A047134
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n-2, n) where T(i,j) counts lattice paths from (0,0)
 *            using j right steps and i up steps such that no up step crosses
 *            the line y = 3x/4: T(i,j) = T(i,j-1) + [4i <= 3j or 4(i-1) >=
 *            3j] * T(i-1,j), T(0,0) = 1. Computed by dynamic programming over
 *            the grid
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 19, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t X = (size_t)n;          /* right steps (x) */
    size_t Y = (size_t)(n - 2);    /* up steps (y) */
    size_t W = Y + 1;
    seq_t *dp = mem_new(seq_t, (X + 1) * W);
    if (!dp) return (seq_t)0;
    for (size_t x = 0; x <= X; ++x) {
        for (size_t y = 0; y <= Y; ++y) {
            seq_t v = 0;
            if (x == 0 && y == 0) {
                v = 1;
            } else {
                if (x > 0) v += dp[(x - 1) * W + y];
                if (y > 0) {
                    if (4 * y <= 3 * x || 4 * (y - 1) >= 3 * x)
                        v += dp[x * W + y - 1];
                }
            }
            dp[x * W + y] = v;
        }
    }
    seq_t r = dp[X * W + Y];
    mem_free(dp);
    return r;
}
