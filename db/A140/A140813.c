/*
 * A140813  Duplicate of A073841.
 * https://oeis.org/A140813
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = lcm{ m : n <= m <= 2n, m composite } (duplicate of
 *            A073841); computed via a prime sieve and the largest power p^e
 *            of each prime p <= n having a multiple in [n,2n]
 * Range:     i8 n <= 4, i16 n <= 10, i32 n <= 18, i64 n <= 26, i128 n <= 26,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    idx_t mx = n * 2;
    size_t sz = (size_t)n + 1;
    unsigned char *comp = (unsigned char *)malloc(sz);
    if (!comp) return 0;
    for (size_t i = 0; i < sz; ++i) comp[i] = 0;

    seq_t result = 1;
    for (idx_t p = 2; p <= n; ++p) {
        if (comp[p]) continue;
        for (idx_t m = p * p; m <= n && p * p <= n; m += p) comp[m] = 1;

        idx_t pp = p;
        idx_t e = 0;
        while (1) {
            idx_t lo = (n + pp - 1) / pp;
            idx_t hi = mx / pp;
            if (lo > hi) break;
            ++e;
            if (pp > mx / p) break;
            pp *= p;
        }
        for (idx_t i = 0; i < e; ++i) result *= (seq_t)p;
    }
    free(comp);
    return result;
}
