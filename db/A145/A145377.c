/*
 * A145377  a(n) = A002324(n) mod 2.
 * https://oeis.org/A145377
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult, changed
 * Formula:   a(n) = A002324(n) mod 2 = A195198(n), i.e. a(n) = 1 if n is a
 *            square or 3 times a square, else 0
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A145377_is_sq(idx_t n)
{
    idx_t lo = 0, hi = (idx_t)1 << 32;
    while (lo < hi)
    {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq < n)
            lo = mid + 1;
        else
            hi = mid;
    }
    return ((unsigned __int128)lo * lo == n);
}

seq_t a(idx_t n)
{
    if (A145377_is_sq(n))
        return (seq_t)1;
    if (n % 3 == 0 && A145377_is_sq(n / 3))
        return (seq_t)1;
    return (seq_t)0;
}
