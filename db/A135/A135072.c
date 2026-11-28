/*
 * A135072  Minimal values of m associated with A135061.
 * https://oeis.org/A135072
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   t = floor(2 n^(3/2)) + 1 = isqrt(4n^3) + 1, D = t^2 - 4n^3, r = isqrt(D):
 *            a(n) = 1 + floor((t - r)/2) if D is a square, else 1 + floor((t - r - 1)/2)
 * Range:     u8 n <= 41, u16 n <= 1627, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 u128;

static u128 isq(u128 v)
{
    u128 r = 0;
    for (u128 b = (u128)1 << 63; b; b >>= 1) if ((r + b) * (r + b) <= v) r += b;
    return r;
}

/* floor((t - sqrt D)/2) with sqrt D irrational in (r, r+1): t - sqrt D lies in
   (t-r-1, t-r), whose halves floor to floor((t-r-1)/2) */
seq_t a(idx_t n)
{
    u128 N = (u128)n, F = 4 * N * N * N, t = isq(F) + 1, D = t * t - F, r = isq(D);
    u128 v = (r * r == D) ? (t - r) / 2 : (t - r - 1) / 2;
    return (seq_t)(1 + v);
}
