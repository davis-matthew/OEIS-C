/*
 * A218706  Number of nonnegative integer solutions to x^2 + 2y^2 <= n^2.
 * https://oeis.org/A218706
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of nonnegative integer solutions to * x^2 + 2y^2
 *            <= n^2 * * Compute by scanning all y with 2y^2 <= n^2 and adding
 *            * floor(sqrt(n^2 - 2y^2)) + 1 (for each admissible x)
 * Range:     u8 n <= 7, u16 n <= 127, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-20)
 * Helpers:   ipow_i32
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/ipow_i32.h"

/* Floor square root by binary search */
static inline seq_t floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (ipow_i32(hi, 2) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        seq_t mid2 = mid * mid;
        if (mid2 <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

seq_t a(idx_t n)
{
    seq_t n_sq = (seq_t)n * (seq_t)n;     /* n^2 (fits in seq_t) */
    seq_t count = 0;

    for (idx_t y = 0;; ++y) {
        seq_t y_sq  = (seq_t)y * (seq_t)y;              /* y^2  */
        seq_t two_y_sq = (seq_t)2 * y_sq;               /* 2y^2 */

        if (two_y_sq > n_sq)            /* no further y possible */
            break;

        seq_t remaining = n_sq - two_y_sq;
        seq_t x_max = floor_sqrt(remaining);           /* max x for this y */
        count += x_max + 1;                            /* include x=0 */
    }

    return count;
}
