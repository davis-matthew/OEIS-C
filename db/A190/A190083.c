/*
 * A190083  n + [n*r/s] + [n*t/s]; r=1, s=sin(2*Pi/5), t=csc(2*Pi/5).
 * https://oeis.org/A190083
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + [n csc(2Pi/5)] + [n csc(2Pi/5)^2] = 3n + [n frac(csc(2Pi/5))]
 *            + [n frac(csc(2Pi/5)^2)]
 *            (each floor exact, from a convergent with denominator near 2^64)
 * Range:     u8 n <= 81, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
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
    return (seq_t)3 * (seq_t)n + (seq_t)beatty_u64(m, 536996955951219788ULL, 10434779372631738545ULL, 1) + (seq_t)beatty_u64(m, 720016798592704030ULL, 6820097006153642399ULL, 1);
}
