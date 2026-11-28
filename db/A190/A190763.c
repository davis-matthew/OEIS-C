/*
 * A190763  Positions of 0 in A190762.
 * https://oeis.org/A190763
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190762(m) = 0, where A190762(m) =
 *            floor((2m+1)*sqrt(1/2)) - 2*floor(m*sqrt(1/2)) -
 *            floor(sqrt(1/2)); found by a linear search
 * Range:     u8 n <= 37, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190763_isqrt(__uint128_t x)
{
    uint64_t r = 0;
    uint64_t bit = (uint64_t)1ULL << 63;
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

static uint64_t A190763_f(uint64_t N)
{
    __uint128_t t1 = (__uint128_t)(2 * N + 1);
    t1 = t1 * t1 * 2;
    uint64_t a1 = A190763_isqrt(t1);
    __uint128_t t2 = (__uint128_t)N * N * 2;
    uint64_t b1 = A190763_isqrt(t2);
    return (a1 / 2) - 2 * (b1 / 2);
}

seq_t a(idx_t n)
{
    uint64_t m = 0;
    idx_t cnt = 0;
    while (cnt < n) {
        m++;
        if (A190763_f(m) == 0)
            cnt++;
    }
    return (seq_t)m;
}
