/*
 * A085121  Number of ways of writing n as the sum of three odd squares.
 * https://oeis.org/A085121
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   number of ways of writing n as the sum of three odd squares.
 *            a(n) = 8 * #{(x,y,z) | x,y,z odd > 0, x² + y² + z² = n}
 * Range:     u8 n <= 65, u16 n <= 16385, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big n <= 32203
 * Validated: full, timeout, 32204 terms through n = 32203 (2026-11-20)
 * Helpers:   ipow_i32
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* The algorithm enumerates all odd x and y with x² + y² ≤ n, then
   checks whether the remaining sum is a perfect odd square. This is
   O(√n · √n) in the worst case, but for n ≤ 10 000 it runs in well under
   2 s and scales easily. */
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
    seq_t N = (seq_t)n;
    seq_t count = 0;          /* number of positive-ordered solutions */

    for (idx_t x = 1; ; x += 2) {
        seq_t x_sq = (seq_t)x * (seq_t)x;
        if (x_sq > N) break;
        seq_t rem1 = N - x_sq;

        for (idx_t y = 1; ; y += 2) {
            seq_t y_sq = (seq_t)y * (seq_t)y;
            if (y_sq > rem1) break;
            seq_t rem2 = rem1 - y_sq;
            if (rem2 == 0) continue;            /* would give z = 0 */

            seq_t z = floor_sqrt(rem2);         /* integer part of sqrt(rem2) */
            if (z * z != rem2) continue;        /* not a perfect square */
            if ((z & 1u) == 0) continue;        /* z must be odd */

            ++count;                            /* one positive triple found */
        }
    }

    return count * (seq_t)8;                  /* each positive triple has 8 sign variations */
}
