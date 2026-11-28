/*
 * A349397  Dirichlet convolution of A064216 with the Dirichlet inverse of its
 *          inverse permutation.
 * https://oeis.org/A349397
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} A064216(n/d) * A323893(d), where A323893 is the
 *            Dirichlet inverse of A048673: A323893(1) = 1, A323893(d) =
 *            -Sum_{e|d, e>1} A048673(e) * A323893(d/e)
 * Range:     i8 n <= 23, i16 n <= 767, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   factor_u64, mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"
#include "../utils/mem.h"

static seq_t A048673_f(uint64_t n)
{
    if (n == 1) return (seq_t)1;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64(n, pr, ex, &cnt);
    seq_t prod = (seq_t)1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t np = next_prime(pr[i]);
        for (uint64_t k = 0; k < ex[i]; ++k)
            prod = prod * (seq_t)np;
    }
    return (prod + (seq_t)1) / (seq_t)2;
}

static int A064216_isprime(uint64_t x)
{
    if (x < 2) return 0;
    if (x < 4) return 1;
    if ((x & 1) == 0) return 0;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t A064216_prevprime(uint64_t p)
{
    for (uint64_t q = p - 1; q >= 2; --q)
        if (A064216_isprime(q)) return q;
    return 2;
}

static seq_t A064216_g(uint64_t m)
{
    uint64_t t = 2ULL * m - 1ULL;
    if (t <= 1) return (seq_t)1;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64(t, pr, ex, &cnt);
    seq_t res = (seq_t)1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t q = A064216_prevprime(pr[i]);
        for (uint64_t k = 0; k < ex[i]; ++k)
            res = res * (seq_t)q;
    }
    return res;
}

static int cmp_u64_a349397(const void *x, const void *y)
{
    uint64_t a1 = *(const uint64_t *)x, b1 = *(const uint64_t *)y;
    return (a1 > b1) - (a1 < b1);
}

static size_t find_div_a349397(const uint64_t *d, size_t D, uint64_t v)
{
    size_t lo = 0, hi = D;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (d[mid] < v) lo = mid + 1; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    if (N > 1) factor_u64(N, pr, ex, &cnt);

    size_t D = 1;
    for (size_t i = 0; i < cnt; ++i) D *= (size_t)(ex[i] + 1);

    uint64_t *divs = (uint64_t *)malloc(D * sizeof(uint64_t));
    size_t len = 1;
    divs[0] = 1;
    for (size_t i = 0; i < cnt; ++i) {
        size_t cur = len;
        uint64_t pw = 1;
        for (uint64_t e = 1; e <= ex[i]; ++e) {
            pw *= pr[i];
            for (size_t j = 0; j < cur; ++j)
                divs[len++] = divs[j] * pw;
        }
    }
    qsort(divs, D, sizeof(uint64_t), cmp_u64_a349397);

    seq_t *f = mem_new(seq_t, D);
    seq_t *b = mem_new(seq_t, D);
    for (size_t i = 0; i < D; ++i) f[i] = A048673_f(divs[i]);

    b[0] = (seq_t)1;
    for (size_t i = 1; i < D; ++i) {
        seq_t s = (seq_t)0;
        for (size_t j = 1; j <= i; ++j) {
            if (divs[i] % divs[j] == 0) {
                size_t k = find_div_a349397(divs, D, divs[i] / divs[j]);
                s += f[j] * b[k];
            }
        }
        b[i] = -s;
    }

    seq_t total = (seq_t)0;
    for (size_t i = 0; i < D; ++i)
        total += A064216_g(N / divs[i]) * b[i];

    mem_free(f);
    mem_free(b);
    free(divs);
    return total;
}
