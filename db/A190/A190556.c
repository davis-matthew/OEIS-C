/*
 * A190556  Positions of 0 in A190555.
 * https://oeis.org/A190556
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor((4m+2)*sqrt(2)) -
 *            4*floor(m*sqrt(2)) - 2 = 0 (A190555(m) = 0); found by linear
 *            search
 * Range:     u8 none, u16 n <= 2, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(k*sqrt(2)) via integer binary search */
static seq_t A190556_fl2(seq_t k)
{
    seq_t x = (seq_t)2 * k * k;
    seq_t lo = 0, hi = (seq_t)2 * k + 1; /* answer in [lo, hi) */
    while (hi - lo > 1)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    while (count < n)
    {
        m++;
        seq_t nb = A190556_fl2(m);
        seq_t nt = A190556_fl2((seq_t)4 * m + 2);
        if (nt == (seq_t)4 * nb + 2)
            count++;
    }
    return m;
}
