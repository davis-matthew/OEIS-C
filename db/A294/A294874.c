/*
 * A294874  a(n) = Product_{d|n, d>1, d = x^(2k) for some maximal k} prime(k).
 * https://oeis.org/A294874
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = prod over divisors d > 1 of n with r = A052409(d) even (r =
 *            gcd of the exponents of d) of prime(r/2); divisors enumerated by
 *            exponent vectors
 * Range:     u8 n <= 575, u16 n <= 9215, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* (The old code was wrong from a(5184) = a(2^6 3^4) = 17280 on.) */
static uint64_t A294874_gcd(uint64_t a, uint64_t b) { while (b) { uint64_t t = a % b; a = b; b = t; } return a; }

static uint64_t A294874_prime(uint64_t k)              /* the k-th prime */
{
    uint64_t p = 1, c = 0;
    while (c < k) {
        uint64_t q;
        p++;
        for (q = 2; q * q <= p && p % q; q++) ;
        if (q * q > p) c++;
    }
    return p;
}

static seq_t A294874_rec(const uint64_t *E, int i, int np, uint64_t g)
{
    seq_t r = 1;
    uint64_t f;
    if (i == np) {
        if (g >= 2 && g % 2 == 0) return (seq_t)A294874_prime(g / 2);
        return (seq_t)1;
    }
    for (f = 0; f <= E[i]; f++)
        r *= A294874_rec(E, i + 1, np, f ? A294874_gcd(g, f) : g);
    return r;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, p, E[64];
    int np = 0;
    if (m < 1) return (seq_t)0;
    for (p = 2; p * p <= m; p++)
        if (m % p == 0) { E[np] = 0; while (m % p == 0) { m /= p; E[np]++; } np++; }
    if (m > 1) E[np++] = 1;
    return A294874_rec(E, 0, np, 0);          /* g = 0: no exponent chosen yet */
}
