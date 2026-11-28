/*
 * A191381  Positions of 1 in A191340.
 * https://oeis.org/A191381
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m such that A191340(m) = 1, where A191340(m) =
 *            (floor(m*sqrt5) mod 2) + (floor(m*(5+sqrt5)/4) mod 2); found by
 *            a linear scan
 * Range:     u8 n <= 125, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A191381_fsqrt(uint64_t x)
{
    uint64_t r = (uint64_t)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, m = 0;
    while (cnt < (uint64_t)n)
    {
        m++;
        uint64_t sq = A191381_fsqrt(5 * m * m);
        uint64_t t = (5 * m + sq) / 4;
        if (((sq & 1) + (t & 1)) == 1)
            cnt++;
    }
    return (seq_t)m;
}
