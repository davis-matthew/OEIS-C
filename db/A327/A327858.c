/*
 * A327858  Greatest common divisor of the arithmetic derivative and the
 *          primorial base exp-function: a(n) = gcd(A003415(n), A276086(n)).
 * https://oeis.org/A327858
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = gcd(n', A276086(n)) = Prod_i prime(i)^min(v(n'), d_i), d_i the primorial base
 *            digits of n (n' the arithmetic derivative; exact)
 * Range:     u8 n <= 374, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t nth_prime_small(uint64_t i)
{
    uint64_t c = 0, p = 1;
    while (c < i) { p++; int pr = 1; for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; } c += pr; }
    return p;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    unsigned __int128 der = 0;                           /* arithmetic derivative n' */
    if (N > 1) {
        uint64_t m = N;
        for (uint64_t p = 2; m > 1; p++) {
            if (p * p > m) p = m;
            if (m % p) continue;
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            der += (unsigned __int128)(N / p) * e;
        }
    }
    seq_t r = 1;
    uint64_t t = N;
    for (uint64_t i = 1; t; i++) {
        uint64_t p = nth_prime_small(i), d = t % p;
        t /= p;
        if (der == 0) { for (uint64_t e = 0; e < d; e++) r *= (seq_t)p; continue; }   /* gcd(0, x) = x */
        uint64_t v = 0;
        unsigned __int128 q = der;
        while (q % p == 0 && v < d) { q /= p; v++; }
        for (uint64_t e = 0; e < v; e++) r *= (seq_t)p;
    }
    return r;
}
