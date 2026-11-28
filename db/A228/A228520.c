/*
 * A228520  a(n) is the smallest number such that if x >= a(n), then pi^*(x) -
 *          pi^*(x/2) >= n, where pi^*(x) is the number of terms of A050376 <=
 *          x.
 * https://oeis.org/A228520
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + max{x : pi*(x) - pi*(floor(x/2)) < n}, with pi*(x) =
 *            number of terms of A050376 <= x; computed by sieve up to p_{3n}
 *            (since a(n) <= R_n < p_{3n})
 * Range:     u8 n <= 24, u16 n <= 3042, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    uint64_t need = (uint64_t)n * 3;
    uint64_t lim = 128, L = 0;
    unsigned char *comp = NULL;
    for (;;) {
        comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        if (!comp) return (seq_t)0;
        uint64_t i, j, cnt = 0;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) {
                cnt++;
                if (cnt == need) { L = i; break; }
            }
        if (L) break;
        free(comp);
        lim *= 2;
    }
    /* mark Fermi-Dirac primes up to L */
    unsigned char *fd = (unsigned char *)calloc((size_t)L + 1, 1);
    uint32_t *c = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    if (!fd || !c) { free(comp); free(fd); free(c); return (seq_t)0; }
    for (uint64_t p = 2; p <= L; p++) {
        if (comp[p]) continue;
        uint64_t q = p;
        for (;;) {
            fd[q] = 1;
            if (q > L / q) break;
            q = q * q;
        }
    }
    for (uint64_t x = 1; x <= L; x++)
        c[x] = c[x - 1] + (fd[x] ? 1u : 0u);
    uint64_t res = 1;
    for (uint64_t x = L; x >= 1; x--) {
        uint64_t f = (uint64_t)c[x] - (uint64_t)c[x / 2];
        if (f < (uint64_t)n) { res = x + 1; break; }
    }
    free(comp); free(fd); free(c);
    return (seq_t)res;
}
