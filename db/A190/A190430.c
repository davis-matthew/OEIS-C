/*
 * A190430  Positions of 2 in A190427.
 * https://oeis.org/A190430
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 2 in A190427, where A190427(k) =
 *            floor((2k+1)*phi) - 2*floor(k*phi) - 1; found by a linear scan
 *            over k
 * Range:     u8 n <= 1, u16 n <= 17, u32 n <= 2264, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 4809
 * Validated: full, timeout, 4809 terms through n = 4809 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190430_fsqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t A190430_fphi(seq_t k)
{
    seq_t sq = k * k * (seq_t)5;
    return (k + A190430_fsqrt(sq)) >> 1;
}

seq_t a(idx_t n)
{
    idx_t cnt = 0;
    seq_t k = 0;
    while (cnt < n)
    {
        k++;
        seq_t fk = A190430_fphi(k);
        seq_t f2 = A190430_fphi(k * 2 + 1);
        if (f2 == fk * 2 + 3)
            cnt++;
    }
    return k;
}
