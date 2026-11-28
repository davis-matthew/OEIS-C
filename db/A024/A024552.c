/*
 * A024552  a(n) = [ n/{n*sqrt(5)} ], where {x} := x - [ x ].
 * https://oeis.org/A024552
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   with t = floor(n sqrt 5) and D = 5n^2 - t^2 > 0,
 *            n/{n sqrt 5} = n(n sqrt 5 + t)/D, so a(n) = floor((isqrt(5n^4) + n t)/D)
 * Range:     u8 n <= 16, u16 n <= 304, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 u128;

static u128 isqrt128(u128 v)
{
    u128 r = 0;
    for (u128 b = (u128)1 << 63; b; b >>= 1) if ((r + b) * (r + b) <= v) r += b;
    return r;
}

/* floor((y + c)/D) = floor((floor(y) + c)/D) for real y and integers c, D > 0 */
seq_t a(idx_t n)
{
    u128 N = (u128)n, t = isqrt128(5 * N * N), D = 5 * N * N - t * t;
    return (seq_t)((isqrt128(5 * N * N * N * N) + N * t) / D);
}
