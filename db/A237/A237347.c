/*
 * A237347  First differences of A078633.
 * https://oeis.org/A237347
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 2 + ceil(2*sqrt(n+1)) - ceil(2*sqrt(n)), i.e.
 *            A078633(n+1) - A078633(n)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t a237347_ceil2sqrt(idx_t n)
{
    /* smallest k with k^2 >= 4n */
    unsigned __int128 t = (unsigned __int128)n * 4;
    idx_t lo = 0, hi = (idx_t)1 << 33;
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        if ((unsigned __int128)mid * mid >= t)
            hi = mid;
        else
            lo = mid + 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    idx_t d = a237347_ceil2sqrt(n + 1) - a237347_ceil2sqrt(n);
    return (seq_t)2 + (seq_t)d;
}
