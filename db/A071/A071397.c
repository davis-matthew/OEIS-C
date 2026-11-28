/*
 * A071397  Rounded total surface area of a regular dodecahedron with edge
 *          length n.
 * https://oeis.org/A071397
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = round(c n^2), c = 3 sqrt(25 + 10 sqrt 5) = 20.6457...;
 *            round(c m) = floor(2cm) - floor(cm) = 21m + [m frac(2c)] - [m
 *            frac(c)], m = n^2, each floor exact (n^2 < 2^64)
 * Range:     u8 n <= 3, u16 n <= 56, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n * (uint64_t)n;
    return (seq_t)21 * (seq_t)m + (seq_t)beatty_u64(m, 4070285481127444745ULL, 13965274138418129807ULL, 0) - (seq_t)beatty_u64(m, 9017779809772787276ULL, 13965274138418129807ULL, 0);
}
