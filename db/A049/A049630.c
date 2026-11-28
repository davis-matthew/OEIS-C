/*
 * A049630  a(n) = Sum_{i=0..floor(n/2)} T(2i,n-2i) where T is A049627.
 * https://oeis.org/A049630
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..floor(n/2)} T(2i,n-2i), T(i,j) = 1 + [i>0] +
 *            [j>0] + Sum_{k=1..min(i,j)} mu(k)*floor(i/k)*floor(j/k) (T =
 *            A049627)
 * Range:     u8 n <= 16, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static void A049630_mu_sieve(int *mu, long long N)
{
    for (long long k = 0; k <= N; k++) mu[k] = 1;
    char *comp = (char *)calloc((size_t)N + 1, 1);
    for (long long p = 2; p <= N; p++) {
        if (comp[p]) continue;
        for (long long m = p; m <= N; m += p) {
            if (m > p) comp[m] = 1;
            mu[m] = -mu[m];
        }
        if (p * p <= N)
            for (long long m = p * p; m <= N; m += p * p) mu[m] = 0;
    }
    free(comp);
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    int *mu = (int *)malloc(sizeof(int) * ((size_t)N + 2));
    A049630_mu_sieve(mu, N);
    seq_t total = 0;
    for (long long i = 0; i <= N; i += 2) {
        long long j = N - i;
        seq_t pos = 1, neg = 0;
        if (i > 0) pos++;
        if (j > 0) pos++;
        long long lim = i < j ? i : j;
        for (long long k = 1; k <= lim; k++) {
            if (mu[k] == 0) continue;
            seq_t t = (seq_t)(i / k) * (seq_t)(j / k);
            if (mu[k] > 0) pos += t; else neg += t;
        }
        total += pos - neg;
    }
    free(mu);
    return total;
}
