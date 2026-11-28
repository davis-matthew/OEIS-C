/*
 * A351234  a(n) = A276085(gcd(A003415(n), A276086(n))).
 * https://oeis.org/A351234
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = A276085(gcd(A003415(n), A276086(n))); A276085 is fully
 *            additive with a(p) = product of primes < p, a(1) = 0.  The gcd is taken as
 *            gcd(n', A276086(n) mod n') with n' = A003415(n) (exact 64-bit residues); for
 *            n' = 0 it is A276086(n) itself and A276085(A276086(n)) = n
 * Range:     u8 n <= 530, u16 n <= 11550, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A351234_isprime(uint64_t c)
{
    if (c < 2) return false;
    for (uint64_t d = 2; d * d <= c; ++d)
        if (c % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    /* n' = A003415(n) */
    uint64_t der = 0;
    if (n > 1) {
        idx_t rem = n;
        for (idx_t p = 2; p * p <= rem; ++p) {
            int e = 0;
            while (rem % p == 0) { rem /= p; ++e; }
            if (e > 0) der += (uint64_t)(n / p) * (uint64_t)e;
        }
        if (rem > 1) der += (uint64_t)(n / rem);
    }
    if (der == 0) return (seq_t)n;

    /* A276086(n) mod n' */
    unsigned __int128 ex = 1 % der;
    {
        idx_t rem = n;
        uint64_t p = 2;
        while (rem > 0) {
            idx_t d = rem % p;
            rem /= p;
            for (idx_t i = 0; i < d; ++i) ex = ex * p % der;
            do ++p; while (!A351234_isprime(p));
        }
    }
    uint64_t x = der, y = (uint64_t)ex;
    while (y) { uint64_t t = x % y; x = y; y = t; }

    /* A276085(g) */
    seq_t result = 0;
    seq_t prod = 1;                                    /* product of primes < d */
    uint64_t rem = x;
    for (uint64_t d = 2; rem > 1; ++d) {
        if (!A351234_isprime(d)) continue;
        uint64_t e = 0;
        while (rem % d == 0) { rem /= d; ++e; }
        if (e > 0) result += (seq_t)e * prod;
        prod *= (seq_t)d;
    }
    return result;
}
