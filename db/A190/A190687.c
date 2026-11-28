/*
 * A190687  Positions of 3 in A190683.
 * https://oeis.org/A190687
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th term equal to 3 in A190683, where
 *            A190683(k) = floor((3k+1)*sqrt(3)) - 3*floor(k*sqrt(3)) - 1;
 *            computed by a linear search over k
 * Range:     u8 n <= 62, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static unsigned __int128 A190687_isqrt(unsigned __int128 x)
{
    unsigned __int128 lo = 0, hi = ((unsigned __int128)1 << 62);
    while (lo < hi) {
        unsigned __int128 mid = (lo + hi) >> 1;
        if (mid * mid > x) hi = mid; else lo = mid + 1;
    }
    return lo - 1;
}

static int A190687_val(uint64_t k)
{
    unsigned __int128 kk = k;
    unsigned __int128 s2 = A190687_isqrt(3 * kk * kk);
    unsigned __int128 m = 3 * kk + 1;
    unsigned __int128 s1 = A190687_isqrt(3 * m * m);
    return (int)(s1 - 3 * s2 - 1);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    uint64_t k = 0;
    while (count < n) {
        k++;
        if (A190687_val(k) == 3) count++;
    }
    return (seq_t)k;
}
