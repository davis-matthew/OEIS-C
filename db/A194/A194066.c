/*
 * A194066  Natural fractal sequence of A087483.
 * https://oeis.org/A194066
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n - floor(x^2/3), where x = floor(sqrt(3n-1)); i.e. a(n)
 *            = 1 + n - s where s = 1 + floor((m+1)^2/3) (A087483) is the
 *            largest term <= n
 * Range:     u8 n <= 97, u16 n <= 97, u32 n <= 97, u64 n <= 97, u128 n <= 97,
 *            big any n
 * Validated: partial, pass, 97 terms through n = 97 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned __int128 t = (unsigned __int128)n * 3u - 1u;
    unsigned __int128 lo = 1, hi = ((unsigned __int128)1) << 33;
    while (lo < hi)
    {
        unsigned __int128 mid = (lo + hi + 1) >> 1;
        if (mid * mid <= t)
            lo = mid;
        else
            hi = mid - 1;
    }
    unsigned __int128 r = (unsigned __int128)n - (lo * lo) / 3u;
    return (seq_t)r;
}
