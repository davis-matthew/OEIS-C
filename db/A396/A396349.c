/*
 * A396349  Antidiagonal sums of A396348.
 * https://oeis.org/A396349
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = Sum_{i=1..n} prime(i)^v(n+1-i, prime(i)), v = p-adic
 *            valuation (antidiagonal sum of A396348)
 * Range:     u8 n <= 120, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    size_t lim = (size_t)n + 1;
    unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
    seq_t total = (seq_t)n;
    idx_t i = 0;
    for (size_t p = 2; p <= lim; ++p) {
        if (comp[p])
            continue;
        for (size_t m = p * p; m <= lim; m += p)
            comp[m] = 1;
        ++i;
        if (i > n)
            break;
        idx_t j = n + 1 - i;
        if ((idx_t)p > j)
            break;
        idx_t t = j;
        seq_t pw = 1;
        while (t % (idx_t)p == 0) {
            t /= (idx_t)p;
            pw *= (seq_t)p;
        }
        if (pw > 1)
            total += pw - 1;
    }
    free(comp);
    return total;
}
