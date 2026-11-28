/*
 * A353336  Sum of A353420 and its Dirichlet inverse.
 * https://oeis.org/A353336
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A353420(n) + A353335(n), where A353335 is the Dirichlet
 *            inverse of A353420: c(1)=1, c(n) = -Sum_{d|n, d>1}
 *            A353420(d)*c(n/d); computed over the divisors of n
 * Range:     i8 n <= 80, i16 n <= 3401, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/next_prime.h"
#include "../utils/mem.h"

static seq_t A353420_a(uint64_t m)
{
    while (m > 0 && (m & 1) == 0)
        m >>= 1;

    seq_t s = 1;
    for (uint64_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            seq_t q = (seq_t)next_prime(p);
            while (m % p == 0) {
                m /= p;
                s *= q;
            }
        }
    }
    if (m > 1)
        s *= (seq_t)next_prime(m);

    seq_t r = s % 6;
    seq_t res = (seq_t)2 * (s / 6) + 1;
    if (r == 5)
        res += 1;
    return res;
}

static int A353336_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static size_t A353336_find(const uint64_t *d, size_t cnt, uint64_t v)
{
    size_t lo = 0, hi = cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (d[mid] < v) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    size_t cap = 64, cnt = 0;
    uint64_t *d = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t i = 1; i * i <= N; i++) {
        if (N % i == 0) {
            if (cnt + 2 > cap) {
                cap *= 2;
                d = (uint64_t *)realloc(d, cap * sizeof(uint64_t));
            }
            d[cnt++] = i;
            if (i != N / i) d[cnt++] = N / i;
        }
    }
    qsort(d, cnt, sizeof(uint64_t), A353336_cmp);

    seq_t *b = mem_new(seq_t, cnt);
    seq_t *c = mem_new(seq_t, cnt);
    for (size_t i = 0; i < cnt; i++)
        b[i] = A353420_a(d[i]);

    c[0] = 1;
    for (size_t i = 1; i < cnt; i++) {
        seq_t sum = 0;
        for (size_t j = 1; j <= i; j++) {
            if (d[i] % d[j] == 0) {
                size_t k = A353336_find(d, cnt, d[i] / d[j]);
                sum += b[j] * c[k];
            }
        }
        c[i] = -sum;
    }
    seq_t res = b[cnt - 1] + c[cnt - 1];
    mem_free(b);
    mem_free(c);
    free(d);
    return res;
}
