/*
 * A190559  Positions of 3 in A190555.
 * https://oeis.org/A190559
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th index m >= 1 with A190555(m) = 3, where A190555(m) =
 *            floor((4m+2)*sqrt(2)) - 4*floor(m*sqrt(2)) - 2; found by linear
 *            search
 * Range:     u8 none, u16 n <= 10, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(t*sqrt(2)) for t >= 1 by integer binary search */
static seq_t A190559_flr2(seq_t t)
{
    seq_t lo = t, hi = (t * 3) / 2 + 1;
    seq_t t2 = t * t * 2;
    while (lo < hi)
    {
        seq_t mid = (lo + hi + 1) / 2;
        if (mid * mid <= t2)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    seq_t count = 0;
    seq_t m = 0;
    for (;;)
    {
        m++;
        seq_t v = A190559_flr2((seq_t)4 * m + 2) - (seq_t)4 * A190559_flr2(m) - (seq_t)2;
        if (v == 3)
        {
            count++;
            if (count == target)
                return m;
        }
    }
}
