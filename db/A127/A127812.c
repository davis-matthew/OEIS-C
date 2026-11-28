/*
 * A127812  Smallest m such that A072594(m) = n.
 * https://oeis.org/A127812
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with A072594(m) = n, where A072594(m) is the
 *            XOR of the primes that divide m to an odd power (A072594(1)=1);
 *            computed by a sieve search with a doubling limit
 * Range:     u8 n <= 24, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 1u)
        return (seq_t)1;

    uint64_t L = 1024;
    for (;;) {
        uint32_t *spf = (uint32_t *)calloc((size_t)(L + 1), sizeof(uint32_t));
        uint32_t *g = (uint32_t *)calloc((size_t)(L + 1), sizeof(uint32_t));
        if (!spf || !g) {
            free(spf);
            free(g);
            return (seq_t)0;
        }
        uint64_t found = 0;
        for (uint64_t i = 2; i <= L; i++) {
            if (spf[i] == 0) {
                spf[i] = (uint32_t)i;
                for (uint64_t j = i * i; j <= L; j += i)
                    if (spf[j] == 0)
                        spf[j] = (uint32_t)i;
            }
            g[i] = g[i / spf[i]] ^ spf[i];
            if ((uint64_t)g[i] == (uint64_t)n) {
                found = i;
                break;
            }
        }
        free(spf);
        free(g);
        if (found)
            return (seq_t)found;
        if (L > ((uint64_t)1 << 30))
            return (seq_t)0;
        L *= 4;
    }
}
