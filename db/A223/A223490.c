/*
 * A223490  Smallest Fermi-Dirac factor of n.
 * https://oeis.org/A223490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = smallest p^(2^j) over the primes p | n and the set bits j
 *            of v_p(n) (the Fermi-Dirac factors of n); a(1) = 1
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The Fermi-Dirac factors of n are the p^(2^j) for each prime p | n and each
   set bit j of v_p(n); a(n) is the smallest (a(1) = 1). The old code looked
   only at primes with odd exponent and missed, e.g., 9 in 99 = 9 * 11. */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, p, best = 0;
    if (n <= 1) return (seq_t)n;
    for (p = 2; m > 1; p = (p == 2 ? 3 : p + 2)) {
        uint64_t e = 0, f;
        if (p > m / p) p = m;                  /* what is left is prime */
        f = p;
        while (m % p == 0) { m /= p; e++; }
        for (; e; e >>= 1) {               /* f = p^(2^j) for bit j of e */
            if ((e & 1) && (best == 0 || f < best)) best = f;
            if (e > 1 && f > UINT64_MAX / f) break;
            f *= f;
        }
    }
    return (seq_t)best;
}
