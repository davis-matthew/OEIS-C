/*
 * A152415  a(n) = A166709(n) + 1.
 * https://oeis.org/A152415
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A166709(n) + 1, where A166709(n) is the number of
 *            distinct sums of consecutive primes among the first n primes.
 *            Computed by a bitset sieve, and the +1 counts the empty sum
 * Range:     u8 n <= 24, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t *A152415_primes(uint64_t n)
{
    uint64_t limit = (n < 6) ? 15 : (n * 20 + 100);
    uint8_t *sieve = (uint8_t *)malloc((size_t)(limit + 1));
    if (!sieve) return NULL;
    for (uint64_t i = 0; i <= limit; ++i) sieve[i] = 1;
    sieve[0] = sieve[1] = 0;
    for (uint64_t p = 2; p * p <= limit; ++p)
        if (sieve[p])
            for (uint64_t m = p * p; m <= limit; m += p) sieve[m] = 0;
    uint64_t *pr = (uint64_t *)malloc((size_t)n * sizeof(uint64_t));
    if (!pr) { free(sieve); return NULL; }
    uint64_t count = 0;
    for (uint64_t i = 2; i <= limit && count < n; ++i)
        if (sieve[i]) pr[count++] = i;
    free(sieve);
    if (count < n) { free(pr); return NULL; }
    return pr;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    uint64_t *primes = A152415_primes((uint64_t)n);
    if (!primes) return (seq_t)0;
    size_t N = (size_t)n;
    uint64_t *cum = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    if (!cum) { free(primes); return (seq_t)0; }
    for (size_t i = 0; i < N; ++i) cum[i + 1] = cum[i] + primes[i];
    size_t words = ((size_t)cum[N] >> 6) + 1;
    uint64_t *bits = (uint64_t *)calloc(words, sizeof(uint64_t));
    if (!bits) { free(cum); free(primes); return (seq_t)0; }
    for (size_t i = 0; i < N; ++i)
        for (size_t j = i; j < N; ++j) {
            size_t s = (size_t)(cum[j + 1] - cum[i]);
            bits[s >> 6] |= ((uint64_t)1 << (s & 63));
        }
    uint64_t count = 0;
    for (size_t w = 0; w < words; ++w)
        count += (uint64_t)__builtin_popcountll(bits[w]);
    free(bits);
    free(cum);
    free(primes);
    /* bit 0 (the empty sum) is not set by the loop, so adding 1 accounts for it */
    return (seq_t)count + 1;
}
