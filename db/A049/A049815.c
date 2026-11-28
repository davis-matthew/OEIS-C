/*
 * A049815  a(n) = Sum_{k=1..n} T(n,k), array T as in A049805.
 * https://oeis.org/A049815
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + Sum_{d=1..n} mu(d)*H(floor(n/d)), where H(t) =
 *            Sum_{m=1..t} Sum_{j=1..m} tau(j) (tau = number of divisors)
 * Range:     u8 n <= 15, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t N = (size_t)n;
    int *tau = (int*)calloc(N + 1, sizeof(int));
    int *mu  = (int*)calloc(N + 1, sizeof(int));
    if (!tau || !mu) abort();
    for (size_t i = 1; i <= N; i++)
        for (size_t j = i; j <= N; j += i) tau[j]++;
    mu[1] = 1;
    for (size_t i = 1; i <= N; i++)
        for (size_t j = 2 * i; j <= N; j += i) mu[j] -= mu[i];

    seq_t *H = mem_new(seq_t, N + 1);
    seq_t D = 0, S = 0, run = 0;
    for (size_t m = 1; m <= N; m++) {
        S += (seq_t)tau[m];     /* sum of tau up to m */
        run += S;               /* H(m) */
        H[m] = run;
    }
    (void)D;

    seq_t pos = (seq_t)n, neg = 0;
    for (size_t d = 1; d <= N; d++) {
        if (mu[d] == 1) pos += H[N / d];
        else if (mu[d] == -1) neg += H[N / d];
    }
    mem_free(H);
    free(tau);
    free(mu);
    return pos - neg;
}
