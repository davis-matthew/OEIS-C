/*
 * A319682  Restricted growth sequence transform of A300832.
 * https://oeis.org/A319682
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A300832, i.e.
 *            a(n) = 1 + number of distinct values among A300832(1..n) first
 *            seen before the first occurrence of A300832(n). Values are
 *            compared through their prime-exponent vectors, since A300832(n)
 *            = Product_{d|n, mu(n/d)=-1} A019565(d)
 * Range:     u8 n <= 347, u16 n <= 43435, u32 n <= 43839, u64 n <= 42946,
 *            u128 n <= 43775, big n <= 43628
 * Validated: full, timeout, 43628 terms through n = 43628 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    int K = 0;
    {
        idx_t t = n;
        while (t) { K++; t >>= 1; }
    }
    int *mu = (int *)calloc(N + 1, sizeof(int));
    uint32_t *vec = (uint32_t *)calloc((N + 1) * (size_t)K, sizeof(uint32_t));
    size_t tsz = 1;
    while (tsz < 2 * N + 2) tsz <<= 1;
    size_t *tab = (size_t *)calloc(tsz, sizeof(size_t));   /* rep index (0 = empty) */
    size_t *rk = (size_t *)calloc(tsz, sizeof(size_t));    /* rank of that entry */
    size_t d, m, i;
    int k;

    mu[1] = 1;
    for (i = 1; i <= N; i++)
        for (m = 2 * i; m <= N; m += i) mu[m] -= mu[i];

    for (d = 1; d <= N; d++) {
        for (m = d; m <= N; m += d) {
            if (mu[m / d] == -1) {
                uint32_t *v = vec + m * (size_t)K;
                for (k = 0; k < K; k++)
                    if ((d >> k) & 1) v[k]++;
            }
        }
    }

    size_t next_rank = 0, result = 0;
    for (m = 1; m <= N; m++) {
        uint32_t *v = vec + m * (size_t)K;
        uint64_t h = 1469598103934665603ULL;
        for (k = 0; k < K; k++) {
            h ^= v[k];
            h *= 1099511628211ULL;
            h ^= h >> 29;
        }
        size_t pos = (size_t)(h & (tsz - 1));
        size_t r = 0;
        for (;;) {
            if (tab[pos] == 0) {
                tab[pos] = m;
                r = ++next_rank;
                rk[pos] = r;
                break;
            }
            if (memcmp(vec + tab[pos] * (size_t)K, v, (size_t)K * sizeof(uint32_t)) == 0) {
                r = rk[pos];
                break;
            }
            pos = (pos + 1) & (tsz - 1);
        }
        if (m == N) result = r;
    }

    free(mu);
    free(vec);
    free(tab);
    free(rk);
    return (seq_t)result;
}
