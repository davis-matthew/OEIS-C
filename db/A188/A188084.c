/*
 * A188084  Positions of 0 in A188083; complement of A188084.
 * https://oeis.org/A188084
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188083(m) = 0, where A188083(m) =
 *            floor((m+2)*sqrt(3)) - floor(m*sqrt(3)) - floor(2*sqrt(3));
 *            found by a linear search
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"

/* floor(m*sqrt(3)) = isqrt(3*m^2), computed in native 64-bit (m is small) */
static uint64_t A188084_floor_r3(uint64_t m)
{
    return isqrt_u64((uint64_t)3 * m * m);
}

static uint64_t A188083_a(uint64_t m)
{
    return A188084_floor_r3(m + 2) - A188084_floor_r3(m) - 3;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    uint64_t m = 0;
    while (count < n)
    {
        m++;
        if (A188083_a(m) == 0)
            count++;
    }
    return (seq_t)m;
}
