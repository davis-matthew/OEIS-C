/*
 * A190764  Positions of 1 in A190762.
 * https://oeis.org/A190764
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190762(m) = 1, where A190762(m) =
 *            floor((2m+1)*sqrt(1/2)) - 2*floor(m*sqrt(1/2)); found by a
 *            linear scan over m
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190764_isqrt(unsigned __int128 x)
{
    uint64_t r = 0;
    uint64_t bit = (uint64_t)1 << 63;
    while (bit != 0 && (unsigned __int128)bit * bit > x)
        bit >>= 1;
    while (bit != 0) {
        uint64_t t = r + bit;
        if ((unsigned __int128)t * t <= x)
            r = t;
        bit >>= 1;
    }
    return r;
}

static int A190764_flag(uint64_t m)
{
    unsigned __int128 p = (unsigned __int128)(2 * m + 1);
    unsigned __int128 q = (unsigned __int128)m;
    uint64_t u = A190764_isqrt(p * p / 2);
    uint64_t v = A190764_isqrt(q * q / 2);
    return (u - 2 * v) == 1;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A190764_flag(m))
            count++;
    }
    return (seq_t)m;
}
