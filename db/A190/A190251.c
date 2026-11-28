/*
 * A190251  Positions of 2 in A190248.
 * https://oeis.org/A190251
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th term equal to 2 in A190248, where
 *            A190248(k) = floor(4k*phi) - 2*floor(k*phi) - floor(2k*phi),
 *            phi=(1+sqrt(5))/2; found by a linear scan
 * Range:     u8 n <= 63, u16 n <= 2700, u32 n <= 2700, u64 n <= 2700,
 *            u128 n <= 2700, big any n
 * Validated: full, pass, 2700 terms through n = 2700 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190251_isqrt(unsigned __int128 x)
{
    uint64_t r = 0;
    uint64_t bit = (uint64_t)1 << 63;
    while (bit) {
        uint64_t t = r | bit;
        if ((unsigned __int128)t * t <= x) r = t;
        bit >>= 1;
    }
    return r;
}

/* floor(k*phi) = (k + floor(sqrt(5k^2))) / 2 */
static uint64_t A190251_fl(uint64_t k)
{
    unsigned __int128 v = (unsigned __int128)k * k * 5;
    return (k + A190251_isqrt(v)) / 2;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    uint64_t k = 0;
    while (count < n) {
        k++;
        uint64_t v = A190251_fl(4 * k) - 2 * A190251_fl(k) - A190251_fl(2 * k);
        if (v == 2) count++;
    }
    return (seq_t)k;
}
