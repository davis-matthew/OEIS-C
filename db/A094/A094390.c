/*
 * A094390  Beatty sequence of exp(Pi/4).
 * https://oeis.org/A094390
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(n*exp(Pi/4)) = 2n + floor(n*frac(exp(Pi/4)))
 *            (each floor exact, from a convergent with denominator near 2^64)
 * Range:     u8 n <= 116, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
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
    return (seq_t)2 * (seq_t)n + (seq_t)beatty_u64(m, 1078015024782914683ULL, 5577476933944556084ULL, 1);
}
