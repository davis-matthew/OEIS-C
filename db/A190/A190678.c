/*
 * A190678  Positions of 1 in A190676.
 * https://oeis.org/A190678
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190676(m) = 1, where A190676(m) =
 *            floor(3*m*sqrt(3)) - 3*floor(m*sqrt(3)); computed by linear
 *            search
 * Range:     u8 n <= 1, u16 n <= 16, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* largest s in [0, hi] with s*s <= x */
static seq_t A190678_isqrt(seq_t x, seq_t hi)
{
    seq_t lo = 0;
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

static seq_t A190678_val(seq_t m)
{
    seq_t mm = m * m;
    seq_t t1 = A190678_isqrt(27 * mm, 6 * m + 1);
    seq_t t2 = A190678_isqrt(3 * mm, 2 * m + 1);
    return t1 - 3 * t2;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    for (;;)
    {
        m++;
        if (A190678_val(m) == 1)
        {
            count++;
            if (count == n)
                return m;
        }
    }
}
