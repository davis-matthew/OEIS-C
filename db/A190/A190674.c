/*
 * A190674  Positions of 1 in A190672.
 * https://oeis.org/A190674
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190672(k) = 1, where A190672(k) =
 *            floor((2k+1)*sqrt(3)) - 2*floor(k*sqrt(3)) - 1; found by a
 *            linear scan
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline unsigned __int128 A190674_fsqrt(unsigned __int128 x)
{
    unsigned __int128 lo = 0, hi = ((unsigned __int128)1 << 64) - 1;
    while (lo <= hi)
    {
        unsigned __int128 mid = (lo + hi) >> 1;
        unsigned __int128 sq  = mid * mid;
        if (sq <= x)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return hi;
}

static int A190674_is_one(unsigned __int128 k)
{
    unsigned __int128 s1 = A190674_fsqrt((unsigned __int128)3 * k * k);
    unsigned __int128 m  = 2 * k + 1;
    unsigned __int128 s2 = A190674_fsqrt((unsigned __int128)3 * m * m);
    return (s2 - 2 * s1 - 1) == 1;
}

seq_t a(idx_t n)
{
    unsigned __int128 k = 0;
    idx_t count = 0;
    while (count < n)
    {
        k++;
        if (A190674_is_one(k))
            count++;
    }
    return (seq_t)k;
}
