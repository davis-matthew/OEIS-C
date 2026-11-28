/*
 * A359826  Parity of A353348, where A353348 is Dirichlet inverse of the
 *          characteristic function for numbers k such that A048675(k) is a
 *          multiple of 3.
 * https://oeis.org/A359826
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A353348(n) mod 2, with A353348 the Dirichlet inverse of
 *            f(k) = [3 | A048675(k)]; b(1)=1, b(n) = -Sum_{d|n, d<n} f(n/d)
 *            b(d), computed mod 2 over the divisors of n
 * Range:     u8 n <= 100000, u16 n <= 100000, u32 n <= 100000,
 *            u64 n <= 100000, u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   factor_u64, prime_pi_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi_u64.h"

static int A353350_f(uint64_t n)
{
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    uint64_t sum = 0;
    size_t i;
    if (n <= 1) return 1;
    factor_u64(n, primes, exps, &cnt);
    for (i = 0; i < cnt; ++i) {
        uint64_t pi = prime_pi_u64(primes[i]);
        uint64_t w = ((pi - 1) & 1) ? 2 : 1;
        sum += (exps[i] % 3) * w;
    }
    return (sum % 3) == 0;
}

static int cmp_u64_a359826(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return (p > q) - (p < q);
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    size_t cap = 64, cnt = 0, i, j;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    unsigned char *b;
    int res;
    if (!d) return 0;
    for (uint64_t k = 1; k * k <= N; ++k) {
        if (N % k == 0) {
            if (cnt + 2 > cap) {
                cap *= 2;
                uint64_t *t = (uint64_t *)realloc(d, cap * sizeof(uint64_t));
                if (!t) { free(d); return 0; }
                d = t;
            }
            d[cnt++] = k;
            if (k != N / k) d[cnt++] = N / k;
        }
    }
    qsort(d, cnt, sizeof(uint64_t), cmp_u64_a359826);
    b = (unsigned char *)malloc(cnt);
    if (!b) { free(d); return 0; }
    b[0] = 1;
    for (i = 1; i < cnt; ++i) {
        int s = 0;
        for (j = 0; j < i; ++j) {
            if (b[j] && d[i] % d[j] == 0) {
                s ^= A353350_f(d[i] / d[j]);
            }
        }
        b[i] = (unsigned char)s;
    }
    res = b[cnt - 1];
    free(b);
    free(d);
    return (seq_t)res;
}
