/*
 * A025077  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2 ], s =
 *          A023532, t = (primes).
 * https://oeis.org/A025077
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(N-i+1), N = n+1, k = floor(N/2), s =
 *            A023532 (0 if i = m(m+3)/2, else 1), t = primes; computed with a
 *            sieve
 * Range:     u8 n <= 16, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n + 1;
    uint64_t k = N / 2;
    unsigned bits = 0;
    uint64_t tmp = N;
    while (tmp) { bits++; tmp >>= 1; }
    uint64_t limit = N * (uint64_t)(bits + 2) + 100;

    unsigned char *comp = (unsigned char *)calloc((size_t)limit + 1, 1);
    uint64_t *pr = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(N + 1));
    uint64_t cnt = 0;
    for (uint64_t i = 2; i <= limit && cnt < N; i++) {
        if (!comp[i]) {
            pr[++cnt] = i; /* pr[j] = j-th prime */
            for (uint64_t j = i * i; j <= limit; j += i) comp[j] = 1;
        }
    }

    seq_t sum = 0;
    uint64_t m = 1;                 /* next zero of s is m(m+3)/2 */
    uint64_t z = m * (m + 3) / 2;
    for (uint64_t i = 1; i <= k; i++) {
        if (i == z) {
            m++;
            z = m * (m + 3) / 2;
            continue;
        }
        sum += (seq_t)pr[N - i + 1];
    }
    free(comp);
    free(pr);
    return sum;
}
