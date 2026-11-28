/*
 * A380151  Classification sequence for the Stolarsky array A035506.
 * https://oeis.org/A380151
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if {gamma + tau n} < 1/2, else 0, gamma = (3 - tau)/2;
 *            gamma + tau n = (3 + tau (2n-1))/2, so a(n) = floor(tau (2n-1))
 *            mod 2, with floor(tau m) = floor((m + isqrt(5 m^2))/2) exactly
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code replaced tau by 1597/987, which is wrong from n = 494. */
static uint64_t A380151_isqrt128(unsigned __int128 x)
{
    uint64_t r = 0, b;
    for (b = (uint64_t)1 << 63; b; b >>= 1) {
        uint64_t t = r | b;
        if ((unsigned __int128)t * t <= x) r = t;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t m = 2 * (uint64_t)n - 1;
    unsigned __int128 s = A380151_isqrt128((unsigned __int128)5 * m * m);
    uint64_t f = (uint64_t)(((unsigned __int128)m + s) / 2);   /* floor(tau m) */
    return (seq_t)(f & 1);
}
