/*
 * A191104  Positions of 1 in A190893.
 * https://oeis.org/A191104
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(3*e*m) - 3*floor(e*m) = 1, i.e.
 *            frac(e*m) in [1/3, 2/3); found by a linear search using 128-bit
 *            fixed-point e
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A191104_u128;

static A191104_u128 A191104_efrac(void)
{
    /* fractional part of e = sum_{k>=2} 1/k!, scaled by 2^128 */
    A191104_u128 term = ((A191104_u128)1) << 127; /* 1/2! */
    A191104_u128 sum = term;
    unsigned k;
    for (k = 3; k < 60; k++) {
        term /= k;
        sum += term;
    }
    return sum;
}

seq_t a(idx_t n)
{
    A191104_u128 F = A191104_efrac();
    A191104_u128 lo = (((A191104_u128)0x5555555555555555ULL) << 64) | (A191104_u128)0x5555555555555555ULL;
    A191104_u128 hi = (((A191104_u128)0xAAAAAAAAAAAAAAAAULL) << 64) | (A191104_u128)0xAAAAAAAAAAAAAAAAULL;
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        m++;
        A191104_u128 x = (A191104_u128)m * F; /* wraps mod 2^128 = fractional part */
        if (x >= lo && x < hi)
            count++;
    }
    return (seq_t)m;
}
