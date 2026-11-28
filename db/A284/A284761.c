/*
 * A284761  a(n) = gcd(A279513(n), A279513(n+1)).
 * https://oeis.org/A284761
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(b(n), b(n+1)), b = A279513 multiplicative with b(p^k) =
 *            p b(k)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* A279513 is multiplicative with b(p^k) = p * b(k), b(1) = 1 (the primes of
   the prime tower factorisation, multiplied). The old code got b(p^k) wrong
   for k > 1 with composite k, e.g. a(255) = gcd(b(255), b(256)) =
   gcd(255, 12) = 3. */
static uint64_t A284761_b(uint64_t n)
{
    uint64_t r = 1, p;
    for (p = 2; p * p <= n; p++) {
        uint64_t e = 0;
        while (n % p == 0) { n /= p; e++; }
        if (e) r *= p * A284761_b(e);
    }
    if (n > 1) r *= n;
    return r;
}

static uint64_t A284761_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m < 1) return (seq_t)0;
    return (seq_t)A284761_gcd(A284761_b(m), A284761_b(m + 1));
}
