/*
 * A140696  a(n) = the number of positive divisors of A140695(n).
 * https://oeis.org/A140696
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000005(A140695(n)); A140695 found by direct search (x
 *            such that d(x) neither divides x nor is coprime to x)
 * Range:     u8 n <= 95, u16 n <= 95, u32 n <= 95, u64 n <= 95, u128 n <= 95,
 *            big any n
 * Validated: partial, pass, 95 terms through n = 95 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A140696_tau(uint64_t m)
{
    uint64_t r = 1, p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            r *= (e + 1);
        }
    }
    if (m > 1) r *= 2;
    return r;
}

static uint64_t A140696_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t x;
    for (x = 1; ; ++x) {
        uint64_t d = A140696_tau(x);
        if (x % d == 0) continue;
        if (A140696_gcd(x, d) <= 1) continue;
        ++count;
        if (count == (uint64_t)n) return (seq_t)d;
    }
}
