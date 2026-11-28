/*
 * A191382  Positions of 2 in A191340.
 * https://oeis.org/A191382
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A191340(k) = 2, where A191340(k) =
 *            (floor(k*sqrt5) mod 2) + (floor(k*(5+sqrt5)/4) mod 2); found by
 *            a linear scan
 * Range:     u8 n <= 1, u16 n <= 32, u32 n <= 3662, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 6027
 * Validated: full, timeout, 6027 terms through n = 6027 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A191382_floor_sqrt(seq_t x)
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

static int A191382_is2(seq_t k)
{
    seq_t sq = A191382_floor_sqrt((seq_t)5 * k * k);
    seq_t t = ((seq_t)5 * k + sq) / (seq_t)4;
    return ((sq & 1) == 1) && ((t & 1) == 1);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 0;
    while (count < n)
    {
        k++;
        if (A191382_is2(k))
            count++;
    }
    return k;
}
