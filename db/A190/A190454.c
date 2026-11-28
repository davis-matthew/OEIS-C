/*
 * A190454  Positions of 2 in A190451.
 * https://oeis.org/A190454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190451(m) = 2, where A190451(m) =
 *            floor((4m+2)*phi) - 4*floor(m*phi) - floor(2*phi), phi =
 *            (1+sqrt(5))/2; found by linear search using exact integer
 *            floor(x*phi) = (x + isqrt(5x^2))/2
 * Range:     u8 n <= 64, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 u128_t;

static u128_t A190454_isqrt(u128_t x)
{
    if (x == 0) return 0;
    unsigned bits = 0;
    u128_t t = x;
    while (t) { bits++; t >>= 1; }
    u128_t r = (u128_t)1 << ((bits + 1) / 2);
    for (;;) {
        u128_t y = (r + x / r) >> 1;
        if (y >= r) break;
        r = y;
    }
    return r;
}

static u128_t A190454_floor_phi(u128_t x)
{
    return (x + A190454_isqrt(5 * x * x)) >> 1;
}

static int A190454_is_two(uint64_t m)
{
    u128_t fa = A190454_floor_phi((u128_t)m);
    u128_t fb = A190454_floor_phi(4 * (u128_t)m + 2);
    u128_t v = fb - 4 * fa - 3;
    return v == 2;
}

seq_t a(idx_t n)
{
    static uint64_t last_n = 0, last_m = 0;
    uint64_t cnt, m;
    if (last_n != 0 && (uint64_t)n >= last_n) {
        cnt = last_n;
        m = last_m;
    } else {
        cnt = 0;
        m = 0;
    }
    while (cnt < (uint64_t)n) {
        m++;
        if (A190454_is_two(m)) cnt++;
    }
    last_n = (uint64_t)n;
    last_m = m;
    return (seq_t)m;
}
