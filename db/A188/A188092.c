/*
 * A188092  Positions of 1 in A188090; complement of A188091.
 * https://oeis.org/A188092
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the n-th m>=1 with floor((m+5)*sqrt(3)) -
 *            floor(m*sqrt(3)) - 8 = 1 (A188090(m)=1); found by linear scan,
 *            floor(k*sqrt(3)) = isqrt(3k^2)
 * Range:     u8 n <= 3, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A188092_fs3(seq_t k)
{
    /* floor(k*sqrt(3)) = isqrt(3*k*k); result lies in [k, 2k] */
    seq_t x = (seq_t)3 * k * k;
    seq_t lo = k, hi = 2 * k + 1; /* find smallest v in (lo,hi] with v*v > x */
    while (lo < hi)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        seq_t d = A188092_fs3((seq_t)m + 5) - A188092_fs3((seq_t)m);
        if (d == (seq_t)9)
            count++;
    }
    return (seq_t)m;
}
