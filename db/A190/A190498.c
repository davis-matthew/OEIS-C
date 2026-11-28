/*
 * A190498  Positions of 1 in A190496.
 * https://oeis.org/A190498
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190496(k) = 1, where A190496(k) =
 *            floor((3k+2)*sqrt(2)) - 3*floor(k*sqrt(2)) - 2; found by a
 *            linear scan
 * Range:     u8 n <= 1, u16 n <= 19, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(k*sqrt(2)) = largest m with m*m <= 2*k*k */
static seq_t A190498_fl_r2(seq_t k)
{
    seq_t x = (seq_t)2 * k * k;
    seq_t lo = 0, hi = (seq_t)2 * k + 2; /* lo^2 <= x < hi^2 */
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

static seq_t A190498_a190496(seq_t k)
{
    seq_t u = A190498_fl_r2((seq_t)3 * k + 2);
    seq_t v = A190498_fl_r2(k);
    return u - (seq_t)3 * v - 2;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 0;
    while (count < n)
    {
        k++;
        if (A190498_a190496(k) == 1)
            count++;
    }
    return k;
}
