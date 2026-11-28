/*
 * A357385  a(n) = A071626(n+1) - A071626(n).
 * https://oeis.org/A357385
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A071626(n+1) - A071626(n), where A071626(m) = number of
 *            distinct exponents in the prime factorization of m! (Legendre's
 *            formula, computed by sieve)
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned long long A357385_distinct(unsigned long long m)
{
    if (m < 2) return 0;
    unsigned char *comp = (unsigned char *)calloc((size_t)m + 1, 1);
    unsigned char *seen = (unsigned char *)calloc((size_t)m + 1, 1);
    if (!comp || !seen) exit(EXIT_FAILURE);
    unsigned long long cnt = 0;
    for (unsigned long long p = 2; p <= m; ++p) {
        if (comp[p]) continue;
        if (p <= m / p)
            for (unsigned long long k = p * p; k <= m; k += p) comp[k] = 1;
        unsigned long long e = 0, q = m / p;
        while (q) { e += q; q /= p; }
        if (!seen[e]) { seen[e] = 1; ++cnt; }
    }
    free(comp);
    free(seen);
    return cnt;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    unsigned long long d1 = A357385_distinct((unsigned long long)n + 1);
    unsigned long long d0 = A357385_distinct((unsigned long long)n);
    return (seq_t)d1 - (seq_t)d0;
}
