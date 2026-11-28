/*
 * A161358  Shorter side (x) of inner rectangle described in A168339.
 * https://oeis.org/A161358
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = x minimizing (x+2)*(y+2) over x <= y with y =
 *            ceil((2n-1)/x), i.e. x*y >= 2n-1 (the rectangle of A168339);
 *            ties go to the larger x (the more square inner rectangle)
 * Range:     u8 n <= 96, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 96 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    const idx_t t = 2 * n - 1;
    idx_t bestx = 1;
    __uint128_t best = 0;
    int have = 0;
    for (idx_t x = 1; x * x <= t; ++x) {
        idx_t y = (t + x - 1) / x;
        if (y < x) break;
        __uint128_t area = (__uint128_t)(x + 2) * (y + 2);
        if (!have || area <= best) {
            best = area;
            bestx = x;
            have = 1;
        }
    }
    return (seq_t)bestx;
}
