/*
 * A194211  Partial sums of A194210.
 * https://oeis.org/A194211
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A194210(j), where A194210(j) =
 *            floor(Sum_{k=1..j} frac(k*Pi/3)); computed in 64-bit fixed point
 *            with frac(Pi/3) = (Pi-3)/3
 * Range:     u8 n <= 35, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;

    /* (Pi - 3) * 10^20, rounded down: 0.14159265358979323846... */
    const unsigned __int128 num = (unsigned __int128)14159265358979323846ULL;
    const unsigned __int128 e10 = (unsigned __int128)10000000000ULL;
    const unsigned __int128 den = (unsigned __int128)3 * e10 * e10;   /* 3 * 10^20 */
    const unsigned __int128 C = (num << 64) / den;                    /* frac(Pi/3) * 2^64 */
    const unsigned __int128 MASK = (((unsigned __int128)1) << 64) - 1;

    unsigned __int128 r = 0;   /* frac(k*Pi/3) scaled by 2^64 */
    unsigned __int128 F = 0;   /* Sum of fractional parts, scaled by 2^64 */
    seq_t S = 0;

    for (idx_t k = 1; k <= n; ++k) {
        r = (r + C) & MASK;
        F += r;
        S += (seq_t)(uint64_t)(F >> 64);   /* A194210(k) */
    }
    return S;
}
