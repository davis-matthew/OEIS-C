/*
 * A004958  a(n) = ceiling(n*phi^3), where phi is the golden ratio, A001622.
 * https://oeis.org/A004958
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = ceiling(n*phi^3) = 4n + floor(n*(sqrt(5)-2)) + 1 for n >= 1
 *            (phi^3 = 2 + sqrt(5) is irrational)
 *            (each floor exact, from a convergent with denominator near 2^64)
 * Range:     u8 n <= 60, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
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
    return m == 0 ? (seq_t)0 : (seq_t)4 * (seq_t)n + (seq_t)beatty_u64(m, 1440033597185408060ULL, 6100080207560938369ULL, 1) + (seq_t)1;
}
