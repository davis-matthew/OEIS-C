/*
 * A119939  Main diagonal of triangle A119937.
 * https://oeis.org/A119939
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A119937(n, n-1) = ((n^2-(n-1)^2)/(n^2*(n-1)^2)) * L(n),
 *            L(n) = lcm_{j=1..n-1} denominator((n^2-j^2)/(n^2*j^2)). The
 *            product is built from prime exponents, so L(n) itself is never
 *            formed
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 23 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"

static uint64_t A119939_gcd64(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static unsigned A119939_val(uint64_t x, uint64_t p)
{
    unsigned e = 0;
    while (x % p == 0) { x /= p; ++e; }
    return e;
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    uint64_t m = (uint64_t)n;
    uint64_t m2 = m * m;
    uint64_t k = m - 1;
    uint64_t k2 = k * k;

    /* reduced fraction for the column k = m-1 */
    uint64_t bk = m2 * k2;
    uint64_t nk = m2 - k2;
    uint64_t gk = A119939_gcd64(bk, nk);
    uint64_t num_red = nk / gk;
    uint64_t den_k = bk / gk;

    seq_t result = (seq_t)num_red;

    /* every prime dividing a denominator divides m*j, so it is <= m */
    for (uint64_t p = 2; p <= m; ++p) {
        bool prime = true;
        for (uint64_t d = 2; d * d <= p; ++d)
            if (p % d == 0) { prime = false; break; }
        if (!prime) continue;

        unsigned emax = 0;
        for (uint64_t j = 1; j < m; ++j) {
            uint64_t j2 = j * j;
            uint64_t b = m2 * j2;
            uint64_t g = A119939_gcd64(b, m2 - j2);
            unsigned e = A119939_val(b / g, p);
            if (e > emax) emax = e;
        }
        unsigned ek = A119939_val(den_k, p);
        for (unsigned i = ek; i < emax; ++i)
            result *= (seq_t)p;
    }
    return result;
}
