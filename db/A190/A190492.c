/*
 * A190492  Positions of 0 in A190491.
 * https://oeis.org/A190492
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor((3k+1)*sqrt(2)) -
 *            3*floor(k*sqrt(2)) - 1 = 0 (A190491(k)=0); found by linear scan
 *            with exact integer square roots
 * Range:     u8 n <= 48, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A190492_isqrt(unsigned __int128 x)
{
    uint64_t r = (uint64_t)sqrt((double)x);
    while ((unsigned __int128)r * r > x) r--;
    while ((unsigned __int128)(r + 1) * (r + 1) <= x) r++;
    return r;
}

seq_t a(idx_t n)
{
    uint64_t k = 0;
    uint64_t cnt = 0;
    while (cnt < (uint64_t)n) {
        k++;
        unsigned __int128 kk = (unsigned __int128)k;
        unsigned __int128 t = 3 * kk + 1;
        uint64_t m1 = A190492_isqrt((unsigned __int128)2 * t * t);
        uint64_t m2 = A190492_isqrt((unsigned __int128)2 * kk * kk);
        if (m1 == 3 * m2 + 1)
            cnt++;
    }
    return (seq_t)k;
}
