/*
 * A154785  Row sums of triangle in A154724.
 * https://oeis.org/A154785
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n*(1 + 2*c(n)), where c(n) = #{d in 1..n-2 : n-d and n+d
 *            both prime}; computed with a sieve
 * Range:     u8 n <= 23, u16 n <= 569, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)n;
    idx_t lim = 2 * n;
    unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
    if (!comp) return (seq_t)n;
    for (idx_t i = 2; i <= lim / i; i++) {
        if (!comp[i]) {
            for (idx_t j = i * i; j <= lim; j += i) comp[j] = 1;
        }
    }
    idx_t c = 0;
    for (idx_t d = 1; d <= n - 2; d++) {
        if (!comp[n - d] && !comp[n + d]) c++;
    }
    free(comp);
    return (seq_t)n * ((seq_t)1 + (seq_t)2 * (seq_t)c);
}
