/*
 * A240990  Smallest integer m such that A240923(m) = n.
 * https://oeis.org/A240990
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m with A240923(m) = n, where A240923(m) =
 *            sigma(m)/g - sigma(m/g), g = gcd(m, sigma(m)); found by
 *            doubling-limit sieve search of sigma
 * Range:     u8 n <= 10, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A240990_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n;
    uint64_t limit = 1024;
    uint64_t start = 1;
    for (;;) {
        uint64_t *sg = (uint64_t *)calloc((size_t)(limit + 1), sizeof(uint64_t));
        if (!sg) return (seq_t)0;
        for (uint64_t d = 1; d <= limit; ++d)
            for (uint64_t k = d; k <= limit; k += d)
                sg[k] += d;
        for (uint64_t m = start; m <= limit; ++m) {
            uint64_t s = sg[m];
            uint64_t g = A240990_gcd(m, s);
            uint64_t num = s / g;
            uint64_t sd = sg[m / g];
            if (num >= sd && num - sd == target) {
                free(sg);
                return (seq_t)m;
            }
        }
        free(sg);
        start = limit + 1;
        limit *= 2;
        if (limit > ((uint64_t)1 << 31)) return (seq_t)0;
    }
}
