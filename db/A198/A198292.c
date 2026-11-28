/*
 * A198292  Irregular triangle with row n being A045917(n) copies of n.
 * https://oeis.org/A198292
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  easy, nonn, tabf
 * Formula:   a(n) = m where row m of the triangle (A045917(m) copies of m, m
 *            >= 1) contains position n-1; computed by sieve + Goldbach
 *            counting
 * Range:     u8 n <= 1794, u16 n <= 1794, u32 n <= 1794, u64 n <= 1794,
 *            u128 n <= 1794, big any n
 * Validated: full, pass, 1793 terms through n = 1794 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n < 2)
        return 0;
    size_t lim = (size_t)(2 * n) + 2;
    unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
    if (!comp)
        exit(EXIT_FAILURE);
    comp[0] = 1;
    comp[1] = 1;
    for (size_t i = 2; i * i <= lim; i++)
        if (!comp[i])
            for (size_t j = i * i; j <= lim; j += i)
                comp[j] = 1;

    idx_t k = n - 1;   /* 1-based position in the flattened triangle */
    idx_t result = 0;
    for (size_t m = 2; m <= lim / 2; m++) {
        idx_t c = 0;
        for (size_t p = 2; p <= m; p++)
            if (!comp[p] && !comp[2 * m - p])
                c++;
        if (k <= c) {
            result = (idx_t)m;
            break;
        }
        k -= c;
    }
    free(comp);
    return (seq_t)result;
}
