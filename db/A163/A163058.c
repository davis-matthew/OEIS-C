/*
 * A163058  Primes in A163057.
 * https://oeis.org/A163058
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   primes among A163057(k) = k + (prime(k+1)-1)/2, in increasing
 *            order; computed with a sieve of Eratosthenes that doubles in
 *            size until n such primes are found
 * Range:     u8 n <= 17, u16 n <= 1050, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    uint64_t lim = 1024;
    if (n < 1) return (seq_t)0;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j, k = 0, cnt = 0;
        if (!comp) return (seq_t)0;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i)
                    comp[j] = 1;
        for (i = 2; i <= lim; i++) {
            if (comp[i]) continue;
            /* i is prime(k+1) for the current k (k = number of earlier primes) */
            if (k >= 1) {
                uint64_t v = k + (i - 1) / 2;
                if (v >= 2 && !comp[v]) {
                    cnt++;
                    if (cnt == (uint64_t)n) {
                        free(comp);
                        return (seq_t)v;
                    }
                }
            }
            k++;
        }
        free(comp);
        lim *= 2;
    }
}
