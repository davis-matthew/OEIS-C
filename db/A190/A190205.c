/*
 * A190205  Positions of 0 in A190204; complement of A190206.
 * https://oeis.org/A190205
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190204(k) = 0, where A190204(k) =
 *            floor(k*sqrt(6)+k/sqrt(6)) - floor(k*sqrt(6)) -
 *            floor(k/sqrt(6)); computed by a linear scan with exact integer
 *            square roots
 * Range:     u8 n <= 127, u16 n <= 5500, u32 n <= 5500, u64 n <= 5500,
 *            u128 n <= 5500, big any n
 * Validated: full, pass, 5500 terms through n = 5500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A190205_isqrt(uint64_t x)
{
    uint64_t r = (uint64_t)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    while (count < (uint64_t)n)
    {
        k++;
        uint64_t k2 = k * k;
        uint64_t fu = A190205_isqrt(6 * k2);
        uint64_t fv = A190205_isqrt(k2 / 6);
        uint64_t s = 7 * k;
        uint64_t fs = A190205_isqrt(s * s / 6);
        if (fs - fu - fv == 0)
            count++;
    }
    return (seq_t)k;
}
