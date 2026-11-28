/*
 * A032634  a(n) = floor(n/e).
 * https://oeis.org/A032634
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = floor(n/e)
 *            (each floor exact, from a convergent with denominator near 2^64)
 * Range:     u8 n <= 695, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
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
    return (seq_t)beatty_u64(m, 2111421691000680031ULL, 5739439214861417731ULL, 0);
}
