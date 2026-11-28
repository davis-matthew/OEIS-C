/*
 * A190499  Positions of 2 in A190496.
 * https://oeis.org/A190499
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190496(m) = 2, where A190496(m) =
 *            floor((3m+2)*sqrt(2)) - 3*floor(m*sqrt(2)) - 2; found by linear
 *            search
 * Range:     u8 n <= 1, u16 n <= 20, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(m*sqrt(2)) = largest s in [m,2m] with s*s <= 2*m*m */
static seq_t A190499_fl2(seq_t m)
{
    seq_t x = (seq_t)2 * m * m;
    seq_t lo = m, hi = (seq_t)2 * m;
    while (lo < hi)
    {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t count = 0;
    seq_t target = (seq_t)n;
    seq_t m = 0;
    for (;;)
    {
        m++;
        seq_t v = A190499_fl2((seq_t)3 * m + 2) - (seq_t)3 * A190499_fl2(m) - 2;
        if (v == 2)
        {
            count++;
            if (count == target)
                return m;
        }
    }
}
