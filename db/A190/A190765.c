/*
 * A190765  Positions of 2 in A190762.
 * https://oeis.org/A190765
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 2 in A190762, where A190762(m) =
 *            floor((2m+1)*r) - 2*floor(m*r), r = sqrt(1/2); computed by a
 *            linear scan using exact integer square roots
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190765_isqrt(__uint128_t x)
{
    uint64_t r = 0;
    uint64_t bit = (uint64_t)1 << 63;
    while (bit != 0 && (__uint128_t)bit * bit > x)
        bit >>= 1;
    while (bit != 0) {
        uint64_t t = r + bit;
        if ((__uint128_t)t * t <= x)
            r = t;
        bit >>= 1;
    }
    return r;
}

static int A190765_is2(uint64_t m)
{
    __uint128_t t1 = (__uint128_t)(2 * m + 1);
    t1 = t1 * t1 * 2;
    uint64_t a1 = A190765_isqrt(t1);
    __uint128_t t2 = (__uint128_t)m * m * 2;
    uint64_t b1 = A190765_isqrt(t2);
    return (a1 / 2) - 2 * (b1 / 2) == 2;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A190765_is2(m))
            count++;
    }
    return (seq_t)m;
}
