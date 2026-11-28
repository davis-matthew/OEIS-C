/*
 * A194209  Partial sums of A194208.
 * https://oeis.org/A194209
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} floor( Sum_{k=1..m} frac(k*Pi/2) ), with
 *            frac(Pi/2) held as a 128-bit binary fraction
 * Range:     u8 n <= 31, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* fractional part of pi/2 as a 128-bit fraction */
    const unsigned __int128 ALPHA =
        (((unsigned __int128)0x921FB54442D18469ULL) << 64) | 0x898CC51701B839A2ULL;
    unsigned __int128 x = 0;
    unsigned __int128 sum_hi = 0; /* sum of top 64 bits of each fraction */
    seq_t total = 0;
    for (idx_t m = 1; m <= n; ++m) {
        x += ALPHA; /* wraps mod 2^128 = frac */
        sum_hi += (unsigned __int128)(uint64_t)(x >> 64);
        uint64_t fl = (uint64_t)(sum_hi >> 64);
        total += (seq_t)fl;
    }
    return total;
}
