/*
 * A066421  a(n) = least k > 0 such that sigma^(k)(n) + 1 is prime, if such k
 *          exists; otherwise 0, where sigma^(k) denotes application of sigma
 *          k times.
 * https://oeis.org/A066421
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 with sigma^(k)(n) + 1 prime (sigma iterated; exact up to 2^127)
 * Range:     u8 n <= 36089, u16 n <= 36089, u32 n <= 36089, u64 n <= 36089,
 *            u128 n <= 36089, big any n
 * Validated: full, pass, 36089 terms through n = 36089 (2026-11-25)
 * Helpers:   factor_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/factor_u128.h"

static fu128 sigma128(fu128 m)
{
    fu128 pr[64];
    int ex[64], c = factor_u128(m, pr, ex);
    fu128 s = 1;
    for (int i = 0; i < c; i++) {
        fu128 t = 1, pk = 1;
        for (int j = 0; j < ex[i]; j++) { pk *= pr[i]; t += pk; }
        s *= t;
    }
    return s;
}

/* The iterates are kept exactly in 128 bits; one that would pass 2^126 is
   not followed further (the search then never ends rather than answer
   wrongly). */
seq_t a(idx_t n)
{
    fu128 x = (fu128)n;
    for (uint64_t k = 1;; k++) {
        if (x >> 124) { volatile int spin = 1; while (spin) {} }   /* never answer wrongly */
        x = sigma128(x);
        if (fu128_isprime(x + 1)) return (seq_t)k;
    }
}
