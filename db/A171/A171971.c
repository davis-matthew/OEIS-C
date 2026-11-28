/*
 * A171971  Integer part of the area of an equilateral triangle with side
 *          length n.
 * https://oeis.org/A171971
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(n^2 sqrt(3)/4) = floor(isqrt(3 n^4)/4)
 * Range:     u8 n <= 24, u16 n <= 389, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 u128;

seq_t a(idx_t n)
{
    u128 N = (u128)n, v = 3 * N * N * N * N, r = 0;
    for (u128 b = (u128)1 << 63; b; b >>= 1) if ((r + b) * (r + b) <= v) r += b;
    return (seq_t)(r / 4);
}
