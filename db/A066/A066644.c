/*
 * A066644  a(n) = floor(surface area of a sphere with radius n).
 * https://oeis.org/A066644
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = floor(4*Pi*n^2) = 12 n^2 + floor(n^2 (4 Pi - 12)), the
 *            floor taken exactly from a convergent with denominator near 2^64;
 *            exact while n^2 < 2^64 (n < 2^32)
 * Range:     u8 n <= 4, u16 n <= 72, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n * (uint64_t)n;
    /* 4 Pi - 12 ~ 477149451439058896 / 842468587426513207 (it is larger) */
    uint64_t f = beatty_u64(m, 477149451439058896ULL, 842468587426513207ULL, 1);
    return (seq_t)12 * (seq_t)n * (seq_t)n + (seq_t)f;
}
