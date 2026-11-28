/*
 * A050256  a(n) = floor(47*(n-3/2)^(3/2)).
 * https://oeis.org/A050256
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(sqrt(2209 (2n-3)^3 / 8)) = isqrt(floor(2209 (2n-3)^3 / 8))
 * Range:     u8 n <= 4, u16 n <= 126, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 u128;

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    u128 u = 2 * (u128)n - 3, v = 2209 * u * u * u / 8, r = 0;
    for (u128 b = (u128)1 << 63; b; b >>= 1) if ((r + b) * (r + b) <= v) r += b;
    return (seq_t)r;
}
