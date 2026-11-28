/*
 * A190684  Positions of 0 in A190683.
 * https://oeis.org/A190684
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190683(k) = 0, where A190683(k) =
 *            floor((3k+1)*sqrt(3)) - 3*floor(k*sqrt(3)) - 1; computed by a
 *            linear scan using integer square roots
 * Range:     u8 n <= 22, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

static unsigned __int128 A190684_isqrt(unsigned __int128 x)
{
    unsigned __int128 s = (unsigned __int128)(uint64_t)sqrt((double)x);
    while (s * s > x) s--;
    while ((s + 1) * (s + 1) <= x) s++;
    return s;
}

static bool A190684_zero(unsigned __int128 m)
{
    unsigned __int128 s2 = A190684_isqrt(3 * m * m);
    unsigned __int128 q = 3 * m + 1;
    unsigned __int128 s1 = A190684_isqrt(3 * q * q);
    return s1 == 3 * s2 + 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    unsigned __int128 m = 0;
    while (count < n) {
        m++;
        if (A190684_zero(m)) count++;
    }
    return (seq_t)m;
}
