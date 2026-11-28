/*
 * A190325  n + [n*r/t] + [n*s/t]; r=1, s=sinh(Pi/2), t=cosh(Pi/2).
 * https://oeis.org/A190325
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + [n sech(Pi/2)] + [n tanh(Pi/2)]
 *            (each floor exact, from a convergent with denominator near 2^64)
 * Range:     u8 n <= 110, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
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
    return (seq_t)n + (seq_t)beatty_u64(m, 2782848632883716159ULL, 6982663898994816079ULL, 1) + (seq_t)beatty_u64(m, 14042249593936730028ULL, 15310705809542848535ULL, 1);
}
