/*
 * A004950  a(n) = round(n*phi^15), where phi is the golden ratio, A001622.
 * https://oeis.org/A004950
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = round(n*phi^15) = floor(2n phi^15) - floor(n phi^15) = 1364n
 *            + floor(n*frac(2 phi^15)) - floor(n*frac(phi^15))
 *            (each floor exact, from a convergent with denominator near 2^64)
 * Range:     u8 n <= 0, u16 n <= 48, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

/* The old code used a fixed-precision rational for the constant(s), which
   drifts by one once n is large enough; beatty_u64 is exact for every
   64-bit n (see db/utils/beatty_u64.h). */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    return (seq_t)1364 * (seq_t)n + (seq_t)beatty_u64(m, 9442843260232184ULL, 6440022564929296993ULL, 1) - (seq_t)beatty_u64(m, 4721421630116092ULL, 6440022564929296993ULL, 1);
}
