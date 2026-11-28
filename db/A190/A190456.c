/*
 * A190456  Positions of 4 in A190451.
 * https://oeis.org/A190456
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th term equal to 4 in A190451, where
 *            A190451(k) = floor((4k+2)*phi) - 4*floor(k*phi) - floor(2*phi),
 *            phi = (1+sqrt(5))/2 (found by a linear scan)
 * Range:     u8 n <= 16, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A190456_isqrt(unsigned __int128 x)
{
    uint64_t r = (uint64_t)sqrtl((long double)x);
    while ((unsigned __int128)r * r > x) r--;
    while ((unsigned __int128)(r + 1) * (r + 1) <= x) r++;
    return r;
}

/* floor(m*phi) = floor((m + floor(sqrt(5 m^2))) / 2) */
static uint64_t A190456_fphi(uint64_t m)
{
    unsigned __int128 v = (unsigned __int128)5 * m * m;
    return ((uint64_t)m + A190456_isqrt(v)) >> 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    uint64_t k = 0;
    while (count < n) {
        k++;
        uint64_t fb = A190456_fphi(4 * k + 2);
        uint64_t fa = A190456_fphi(k);
        uint64_t v = fb - 4 * fa - 3;
        if (v == 4) count++;
    }
    return (seq_t)k;
}
