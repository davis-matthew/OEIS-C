/*
 * A190562  Positions of 0 in A190561.
 * https://oeis.org/A190562
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor((4m+3)*sqrt(2)) -
 *            4*floor(m*sqrt(2)) - 4 = 0 (A190561(m)=0); found by linear scan
 *            with exact integer square roots
 * Range:     u8 n <= 47, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A190562_isqrt(uint64_t x)
{
    uint64_t r = (uint64_t)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n)
    {
        m++;
        uint64_t t = 4 * m + 3;
        uint64_t first = A190562_isqrt(2 * t * t);
        uint64_t second = A190562_isqrt(2 * m * m);
        if (first == 4 * second + 4)
            count++;
    }
    return (seq_t)m;
}
