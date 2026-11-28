/*
 * A190885  Positions of 3 in A189480.
 * https://oeis.org/A190885
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor(4k*sqrt(5)) - 4*floor(k*sqrt(5)) =
 *            3 (positions of 3 in A189480); computed by a linear scan with
 *            exact integer square roots
 * Range:     u8 none, u16 n <= 6, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190885_fsqrt5(seq_t k)
{
    /* floor(k*sqrt(5)) = floor(sqrt(5k^2)); it lies in [2k, 2k + k/4 + 1] */
    seq_t x = (seq_t)5 * k * k;
    seq_t lo = 2 * k, hi = 2 * k + k / 4 + 2;
    while (lo + 1 < hi)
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
    seq_t target = (seq_t)n;
    seq_t count = 0;
    seq_t k = 0;
    while (count < target)
    {
        k++;
        seq_t s = A190885_fsqrt5(k);
        seq_t x = (seq_t)80 * k * k;
        seq_t t = (seq_t)4 * s + 3;
        /* value is 3 iff floor(4k*sqrt5) = 4s+3 */
        if (t * t <= x)
            count++;
    }
    return k;
}
