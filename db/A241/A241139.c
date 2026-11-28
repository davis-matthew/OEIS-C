/*
 * A241139  Number of nonprimes in factorization of n! over distinct terms of
 *          A050376.
 * https://oeis.org/A241139
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A177329(n) - A055460(n) = Sum_{primes p<=n}
 *            popcount(floor(e_p/2)), where e_p = Sum_{k>=1} floor(n/p^k) is
 *            the exponent of p in n!
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    size_t sz = (size_t)n + 1;
    bool *comp = (bool *)calloc(sz, sizeof(bool));
    if (!comp) return (seq_t)0;
    seq_t sum = 0;
    for (size_t p = 2; p <= (size_t)n; ++p) {
        if (comp[p]) continue;
        for (size_t j = p * p; j <= (size_t)n && p * p <= (size_t)n; j += p)
            comp[j] = true;
        uint64_t e = 0;
        uint64_t t = (uint64_t)n / p;
        while (t) {
            e += t;
            t /= p;
        }
        uint64_t v = e >> 1;
        unsigned bits = 0;
        while (v) {
            bits += (unsigned)(v & 1);
            v >>= 1;
        }
        sum += (seq_t)bits;
    }
    free(comp);
    return sum;
}
