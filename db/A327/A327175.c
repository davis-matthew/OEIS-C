/*
 * A327175  Positions of 0's in {A327174(n) : n > 0}.
 * https://oeis.org/A327175
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = k-th... i.e. a(n) = n-th k >= 1 with A327174(k) = 0,
 *            where A327174(k) = floor((2k+1)*phi) - floor((k+1)*phi) -
 *            floor(k*phi); found by linear scan with exact integer arithmetic
 * Range:     u8 n <= 128, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A327175_u128;

static A327175_u128 A327175_isqrt(A327175_u128 v)
{
    if (v == 0) return 0;
    unsigned bits = 0;
    A327175_u128 t = v;
    while (t) { bits++; t >>= 1; }
    A327175_u128 x = (A327175_u128)1 << ((bits + 1) / 2);
    for (;;) {
        A327175_u128 y = (x + v / x) >> 1;
        if (y >= x) break;
        x = y;
    }
    return x;
}

/* floor(k*phi) = floor((k + floor(k*sqrt5)) / 2) */
static A327175_u128 A327175_floor_phi(uint64_t k)
{
    A327175_u128 kk = (A327175_u128)k;
    A327175_u128 s = A327175_isqrt(5 * kk * kk);
    return (kk + s) / 2;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    while (count < (uint64_t)n) {
        k++;
        A327175_u128 v = A327175_floor_phi(2 * k + 1)
                       - A327175_floor_phi(k + 1)
                       - A327175_floor_phi(k);
        if (v == 0) count++;
    }
    return (seq_t)k;
}
