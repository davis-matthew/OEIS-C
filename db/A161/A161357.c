/*
 * A161357  Longer side (x) of inner rectangle described in A168339.
 * https://oeis.org/A161357
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = longer side of the optimal (x,y) minimizing (x+2)(y+2)
 *            subject to x*y >= 2n-1 (A168339); found by search over x
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    const idx_t thresh = 2 * n - 1;
    __uint128_t best_area = (__uint128_t)-1;
    idx_t best_long = 0;
    for (idx_t x = 1; (__uint128_t)x * x <= thresh; ++x) {
        idx_t y = (thresh + x - 1) / x;
        __uint128_t area = (__uint128_t)(x + 2) * (y + 2);
        idx_t lng = (x > y) ? x : y;
        if (area < best_area || (area == best_area && lng < best_long)) {
            best_area = area;
            best_long = lng;
        }
    }
    return (seq_t)best_long;
}
