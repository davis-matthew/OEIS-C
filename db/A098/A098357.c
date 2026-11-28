/*
 * A098357  a(n) = A061017(n) - pi(n+1).
 * https://oeis.org/A098357
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A061017(n) - pi(n+1), where A061017(n) = min{k :
 *            Sum_{i=1..k} tau(i) >= n}; computed by sieves
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    /* A061017(n): smallest k with cumulative divisor count >= n (k <= n) */
    unsigned int *tau = (unsigned int *)calloc((size_t)n + 2, sizeof(unsigned int));
    if (!tau) return (seq_t)0;
    for (idx_t i = 1; i <= n; i++)
        for (idx_t j = i; j <= n; j += i)
            tau[j]++;

    idx_t s = 0, k = 0;
    while (s < n)
    {
        k++;
        s += tau[k];
    }
    free(tau);

    /* pi(n+1) by sieve of Eratosthenes */
    idx_t m = n + 1;
    unsigned char *comp = (unsigned char *)calloc((size_t)m + 1, 1);
    if (!comp) return (seq_t)0;
    idx_t cnt = 0;
    for (idx_t i = 2; i <= m; i++)
    {
        if (!comp[i])
        {
            cnt++;
            if (i <= m / i)
                for (idx_t j = i * i; j <= m; j += i)
                    comp[j] = 1;
        }
    }
    free(comp);

    return (seq_t)(k - cnt);
}
