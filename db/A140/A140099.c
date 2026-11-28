/*
 * A140099  A Beatty sequence: a(n) = [n*(1+t)], where t = tribonacci constant
 *          (A058265); complement of A140098.
 * https://oeis.org/A140099
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(n*(1+t)), t the tribonacci constant; = 2n + floor(n*frac(1+t))
 *            (each floor exact, from a convergent with denominator near 2^64)
 * Range:     u8 n <= 90, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-22)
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
    return (seq_t)2 * (seq_t)n + (seq_t)beatty_u64(m, 4520184800344700571ULL, 5385745422839757827ULL, 1);
}
