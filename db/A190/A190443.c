/*
 * A190443  Positions of 2 in A190440.
 * https://oeis.org/A190443
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(4*m*phi) - 4*floor(m*phi) = 2 (phi
 *            = golden ratio); found by linear search using exact integer
 *            square roots
 * Range:     u8 n <= 65, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A190443_isqrt(uint64_t x)
{
    uint64_t r = (uint64_t)sqrtl((long double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        uint64_t s1 = A190443_isqrt(5 * m * m);
        uint64_t s2 = A190443_isqrt(20 * m * m);
        uint64_t fl = (m + s1) / 2;
        uint64_t f4 = 2 * m + s2;
        if (f4 - 4 * fl == 2) count++;
    }
    return (seq_t)m;
}
