/*
 * A049754  a(n) = T(n,n+2), array T as in A049747.
 * https://oeis.org/A049754
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+2) = 2 + #{(x,y): x,y>=1, gcd(x,y)=1, x^2+y^2 <=
 *            n^2+(n+2)^2}; direct lattice count
 * Range:     u8 n <= 15, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A049754_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t r2 = m * m + (m + 2) * (m + 2);
    uint64_t cnt = 2;
    uint64_t x = 1;
    while ((x + 1) * (x + 1) <= r2) ++x;   /* x = floor(sqrt(r2)) */
    for (uint64_t y = 1; y * y < r2; ++y) {
        uint64_t rem = r2 - y * y;
        while (x * x > rem) --x;
        for (uint64_t u = 1; u <= x; ++u)
            if (A049754_gcd(u, y) == 1) ++cnt;
    }
    return (seq_t)cnt;
}
