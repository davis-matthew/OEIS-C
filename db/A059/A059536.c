/*
 * A059536  Beatty sequence for zeta(2)/(zeta(2)-1).
 * https://oeis.org/A059536
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = floor(n*alpha), alpha = zeta(2)/(zeta(2)-1) = pi^2/(pi^2-6)
 *            = 2 + b; floor(n*b) is taken exactly from a convergent of b with
 *            denominator near 2^64
 * Range:     u8 n <= 100, u16 n <= 2000, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    /* alpha - 2 ~ 5950756751318829957 / 10808825612712608729 (it is smaller) */
    uint64_t f = beatty_u64((uint64_t)n, 5950756751318829957ULL, 10808825612712608729ULL, 0);
    return (seq_t)2 * (seq_t)n + (seq_t)f;
}
