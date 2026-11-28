/*
 * A383214  a(n) = A067434(n) - A383213(n).
 * https://oeis.org/A383214
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A067434(n) - A383213(n), where A067434(n) = number of
 *            distinct primes dividing binomial(2n,n) and A383213(n) = number
 *            of distinct primes dividing binomial(2n,n+1); computed by a
 *            sieve plus Legendre's formula
 * Range:     i8 n <= 80, i16 n <= 80, i32 n <= 80, i64 n <= 80, i128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static long long leg_val(uint64_t m, uint64_t p)
{
    long long e = 0;
    while (m) { m /= p; e += (long long)m; }
    return e;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    uint64_t lim = 2 * (uint64_t)n;
    unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
    if (!comp) return (seq_t)0;
    long long c1 = 0, c2 = 0;
    for (uint64_t p = 2; p <= lim; ++p) {
        if (comp[p]) continue;
        if (p * p <= lim) {
            for (uint64_t j = p * p; j <= lim; j += p) comp[j] = 1;
        }
        long long base = leg_val(lim, p);
        long long e1 = base - 2 * leg_val((uint64_t)n, p);
        long long e2 = base - leg_val((uint64_t)n + 1, p) - leg_val((uint64_t)n - 1, p);
        if (e1 > 0) ++c1;
        if (e2 > 0) ++c2;
    }
    free(comp);
    return (seq_t)(c1 - c2);
}
