/*
 * A191337  Positions of 0 in A191336.
 * https://oeis.org/A191337
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A191336(k) = 0, where A191336(k) =
 *            (floor(k*sqrt(3)) mod 2) + (floor(k*(3+sqrt(3))/2) mod 2);
 *            computed by a linear scan
 * Range:     u8 n <= 63, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A191337_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 0xFFFFFFFFULL;
    while (lo < hi)
    {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

static int A191337_val(uint64_t m)
{
    uint64_t a_n = A191337_isqrt(3 * m * m);
    uint64_t b_n = (3 * m + a_n) / 2;
    return (int)((a_n & 1) + (b_n & 1));
}

seq_t a(idx_t n)
{
    uint64_t count = 0, m = 0;
    if (n == 0)
        return 0;
    while (count < (uint64_t)n)
    {
        m++;
        if (A191337_val(m) == 0)
            count++;
    }
    return (seq_t)m;
}
