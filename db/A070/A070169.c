/*
 * A070169  Rounded total surface area of a regular tetrahedron with edge
 *          length n.
 * https://oeis.org/A070169
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = round(n^2 sqrt(3)) = floor(2m sqrt3) - floor(m sqrt3), m =
 *            n^2 (floor(x+1/2) = floor(2x) - floor(x)); each floor exact from a
 *            convergent, so exact while n^2 < 2^64
 * Range:     u8 n <= 12, u16 n <= 194, u32 n <= 10000, u64 n <= 10000,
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
    /* floor(2m sqrt3) = 3m + B(frac 2sqrt3), floor(m sqrt3) = m + B(frac sqrt3) */
    return (seq_t)2 * (seq_t)m + (seq_t)beatty_u64(m, 1871582937629476513ULL, 4032700763331654178ULL, 0) - (seq_t)beatty_u64(m, 5904283700961130691ULL, 8065401526663308356ULL, 0);
}
