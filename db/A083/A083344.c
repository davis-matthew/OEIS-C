/*
 * A083344  a(n) = A082457(n) - A066715(n) = gcd(2n+1, A057643(2n+1)) -
 *          gcd(2n+1, A000203(2n+1)).
 * https://oeis.org/A083344
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   m = 2n+1: a(n) = gcd(m, lcm_{d|m}(d+1)) - gcd(m, sigma(m)); the first gcd is
 *            Prod_{p|m} p^min(v_p(m), max_d v_p(d+1))
 * Range:     i8 n <= 471, i16 n <= 16446, i32 n <= 32768, i64 n <= 32768,
 *            i128 n <= 32768, big any n
 * Validated: full, pass, 32768 terms through n = 32768 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t g64(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

seq_t a(idx_t n)
{
    uint64_t m = 2 * (uint64_t)n + 1, divs[8192], c = 0, sigma = 0;
    for (uint64_t i = 1; i * i <= m; i++)
        if (m % i == 0) { divs[c++] = i; if (i != m / i) divs[c++] = m / i; }
    for (uint64_t i = 0; i < c; i++) sigma += divs[i];
    uint64_t g1 = 1, t = m;
    for (uint64_t p = 2; t > 1; p++) {
        if (p * p > t) p = t;
        if (t % p) continue;
        uint64_t vm = 0, vmax = 0;
        while (t % p == 0) { t /= p; vm++; }
        for (uint64_t i = 0; i < c; i++) {
            uint64_t x = divs[i] + 1, v = 0;
            while (x % p == 0) { x /= p; v++; }
            if (v > vmax) vmax = v;
        }
        for (uint64_t i = 0; i < (vm < vmax ? vm : vmax); i++) g1 *= p;
    }
    return (seq_t)((int64_t)g1 - (int64_t)g64(m, sigma));
}
