/*
 * A190488  Positions of 0 in A190487.
 * https://oeis.org/A190488
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor(3*k*sqrt(2)) - 3*floor(k*sqrt(2))
 *            = 0 (A190487(k)=0); found by linear scan
 * Range:     u8 n <= 85, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A190488_isqrt(unsigned __int128 x)
{
    uint64_t r = (uint64_t)sqrt((double)x);
    while ((unsigned __int128)r * r > x) r--;
    while ((unsigned __int128)(r + 1) * (r + 1) <= x) r++;
    return r;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n) {
        k++;
        unsigned __int128 kk = (unsigned __int128)k * k;
        uint64_t r1 = A190488_isqrt(kk * 2);
        uint64_t r2 = A190488_isqrt(kk * 18);
        if (r2 == 3 * r1) count++;
    }
    return (seq_t)k;
}
