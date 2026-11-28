/*
 * A049758  a(n) = T(n,3), array T as in A049747.
 * https://oeis.org/A049758
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,3) = 2 + #{(x,y): x,y>=1, gcd(x,y)=1, x^2+y^2 <=
 *            n^2+9} (direct count)
 * Range:     u8 n <= 22, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A049758_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static uint64_t A049758_isqrt(uint64_t x)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 1) <= x) ++r;
    return r;
}

seq_t a(idx_t n)
{
    uint64_t r2 = (uint64_t)n * (uint64_t)n + 9;
    uint64_t maxy = A049758_isqrt(r2);
    uint64_t cnt = 2;
    uint64_t mx = maxy;
    for (uint64_t y = 1; y <= maxy; ++y) {
        uint64_t rem = r2 - y * y;
        while (mx * mx > rem) --mx;
        for (uint64_t x = 1; x <= mx; ++x)
            if (A049758_gcd(x, y) == 1) ++cnt;
    }
    return (seq_t)cnt;
}
