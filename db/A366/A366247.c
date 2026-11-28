/*
 * A366247  The number of infinitary divisors of n that are "Fermi-Dirac
 *          primes" (A050376) and terms of A366243.
 * https://oeis.org/A366247
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   additive with a(p^e) = A139352(e) = number of base-4 digits of e that are 2 or 3
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t s139352(uint64_t e) { uint64_t c = 0; for (; e; e /= 4) c += (e % 4) / 2; return c; }

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, r = 0;
    for (uint64_t p = 2; p * p <= m; p++)
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            r += s139352(e);
        }
    if (m > 1) r += s139352(1);
    return (seq_t)r;
}
