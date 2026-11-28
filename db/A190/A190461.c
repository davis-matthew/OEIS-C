/*
 * A190461  Positions of 3 in A190457.
 * https://oeis.org/A190461
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   not stated
 * Range:     u8 n <= 64, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Search: a(n) = n-th m >= 1 with A190457(m) = 3, where
   A190457(m) = floor((4m+3)*phi) - 4*floor(m*phi) - floor(3*phi), floor(3*phi) = 4,
   and floor(k*phi) = (k + floor(sqrt(5*k^2)))/2 */
#include <stdbool.h>
#include <stdint.h>
#include "../utils/isqrt_u64.h"

/* floor(k*phi) for k < ~1.9e9, computed exactly in 64-bit integers */
static uint64_t A190461_floor_phi(uint64_t k)
{
    uint64_t r = isqrt_u64((uint64_t)5 * k * k);
    return (k + r) / 2;
}

static uint64_t A190461_A190457(uint64_t m)
{
    uint64_t fn = A190461_floor_phi(m);
    uint64_t fm = A190461_floor_phi((uint64_t)4 * m + 3);
    return fm - (uint64_t)4 * fn - (uint64_t)4;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    uint64_t m = 0;
    while (count < n)
    {
        m++;
        if (A190461_A190457(m) == 3)
            count++;
    }
    return (seq_t)m;
}
