/*
 * A186431  Row sums of A186430.
 * https://oeis.org/A186431
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=0..n} A053657(n)/(A053657(k)*A053657(n-k)),
 *            A053657(0)=1; computed via prime exponents
 * Range:     u8 n <= 4, u16 n <= 12, u32 n <= 20, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* exponent of prime p in A053657(m), m>=1: Sum_{k>=0} floor((m-1)/((p-1)p^k)); 0 for m=0 */
static long long A186431_exp(long long p, long long m)
{
    if (m <= 0) return 0;
    long long rem = m - 1;
    long long denom = p - 1;
    long long e = 0;
    while (denom <= rem) {
        e += rem / denom;
        if (denom > rem / p) break;
        denom *= p;
    }
    return e;
}

static seq_t A186431_pow(seq_t b, long long e)
{
    seq_t r = 1;
    while (e > 0) {
        if (e & 1) r = r * b;
        e >>= 1;
        if (e) b = b * b;
    }
    return r;
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    if (N <= 1) return (seq_t)(N == 0 ? 1 : 2);

    uint8_t *comp = (uint8_t *)calloc((size_t)N + 1, 1);
    long long *primes = (long long *)malloc(sizeof(long long) * ((size_t)N + 1));
    long long *en = (long long *)malloc(sizeof(long long) * ((size_t)N + 1));
    size_t cnt = 0;
    for (long long p = 2; p <= N; ++p) {
        if (comp[p]) continue;
        primes[cnt++] = p;
        for (long long m = p * p; m <= N; m += p) comp[m] = 1;
    }
    /* exponents for each prime at index n */
    for (size_t i = 0; i < cnt; ++i) en[i] = A186431_exp(primes[i], N);

    seq_t total = 0;
    for (long long k = 0; k <= N; ++k) {
        seq_t term = 1;
        for (size_t i = 0; i < cnt; ++i) {
            long long d = en[i] - A186431_exp(primes[i], k) - A186431_exp(primes[i], N - k);
            if (d > 0) term = term * A186431_pow((seq_t)primes[i], d);
        }
        total = total + term;
    }
    free(comp);
    free(primes);
    free(en);
    return total;
}
