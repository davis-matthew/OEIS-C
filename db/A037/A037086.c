/*
 * A037086  Beatty sequence for sqrt(Pi).
 * https://oeis.org/A037086
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = floor(n*sqrt(pi)) = n + floor(n*(sqrt(pi)-1)), the floor
 *            taken exactly from a convergent with denominator near 2^64
 * Range:     u8 n <= 144, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    /* sqrt(pi) - 1 ~ 3339596695656479906 / 4323360795912412649 (it is larger) */
    uint64_t f = beatty_u64((uint64_t)n, 3339596695656479906ULL, 4323360795912412649ULL, 1);
    return (seq_t)n + (seq_t)f;
}
