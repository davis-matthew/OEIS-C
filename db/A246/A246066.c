/*
 * A246066  Least k such that Lppf(k) > Gpf(k) + n, where Lppf(k) is the
 *          largest prime power factor of k and Gpf(k) is the greatest prime
 *          factor of k.
 * https://oeis.org/A246066
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with Lppf(k) > Gpf(k) + n, searched from k = 2 (k <=
 *            the least power of 2 above n + 2)
 * Range:     u8 n <= 239, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* a(n) = least k with Lppf(k) > Gpf(k) + n, Lppf the largest p^e exactly
   dividing k and Gpf the largest prime of k. A power of 2 with 2^e - 2 > n
   always works, so k is searched upward from 2 with a smallest-prime-factor
   sieve. (The old code looked only at powers of 2 and missed 11^3 = 1331.) */
static uint32_t *A246066_spf = NULL;
static uint64_t A246066_lim = 0;

static void A246066_sieve(uint64_t L)
{
    uint64_t i, j;
    if (L <= A246066_lim) return;
    free(A246066_spf);
    A246066_spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    if (!A246066_spf) exit(EXIT_FAILURE);
    for (i = 2; i <= L; i++)
        if (!A246066_spf[i])
            for (j = i; j <= L; j += i)
                if (!A246066_spf[j]) A246066_spf[j] = (uint32_t)i;
    A246066_lim = L;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, L = 4, k;
    while (L - 2 <= N) L *= 2;                 /* 2^e with 2^e - 2 > n */
    A246066_sieve(L);
    for (k = 2; k <= L; k++) {
        uint64_t x = k, lpp = 0, gpf = 0;
        while (x > 1) {
            uint64_t q = A246066_spf[x], pe = 1;
            while (x % q == 0) { x /= q; pe *= q; }
            if (pe > lpp) lpp = pe;
            if (q > gpf) gpf = q;
        }
        if (lpp > gpf + N) return (seq_t)k;
    }
    return (seq_t)L;
}
