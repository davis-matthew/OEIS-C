/*
 * A378214  Dirichlet inverse of A369255, where A369255(n) = A140773(n) mod 2.
 * https://oeis.org/A378214
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1, a(n) = -Sum_{d|n, d<n} A369255(n/d) * a(d), where
 *            A369255(n) = (Sum_{m|n} ceil(tau(m)/2)) mod 2
 * Range:     i8 n <= 20000, i16 n <= 20000, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static void A369255_dfs(const uint64_t *exps, size_t idx, size_t cnt,
                        uint64_t d_val, uint64_t *total)
{
    if (idx == cnt) {
        *total += (d_val + 1) >> 1;
        return;
    }
    for (uint64_t f = 0; f <= exps[idx]; ++f) {
        A369255_dfs(exps, idx + 1, cnt, d_val * (f + 1), total);
    }
}

static int A369255_a(uint64_t n)
{
    uint64_t temp = n;
    uint64_t exps[64];
    size_t cnt = 0;
    uint64_t e = 0;

    while (temp != 0 && (temp & 1ULL) == 0) {
        temp >>= 1;
        ++e;
    }
    if (e) exps[cnt++] = e;

    for (uint64_t p = 3; p <= temp / p; p += 2) {
        if (temp % p == 0) {
            e = 0;
            while (temp % p == 0) {
                temp /= p;
                ++e;
            }
            exps[cnt++] = e;
        }
    }
    if (temp > 1) exps[cnt++] = 1;

    uint64_t total = 0;
    A369255_dfs(exps, 0, cnt, 1, &total);
    return (int)(total & 1ULL);
}

static int A378214_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N <= 1) return (seq_t)1;

    size_t k = 0;
    for (uint64_t i = 1; i <= N / i; ++i)
        if (N % i == 0) k += (i == N / i) ? 1 : 2;

    uint64_t *dv = (uint64_t *)malloc(k * sizeof(uint64_t));
    unsigned char *fv = (unsigned char *)malloc(k);
    size_t c = 0;
    for (uint64_t i = 1; i <= N / i; ++i)
        if (N % i == 0) {
            dv[c++] = i;
            if (i != N / i) dv[c++] = N / i;
        }
    qsort(dv, k, sizeof(uint64_t), A378214_cmp);

    for (size_t i = 0; i < k; ++i) fv[i] = (unsigned char)A369255_a(dv[i]);

    seq_t *av = mem_new(seq_t, k);
    av[0] = 1;
    for (size_t i = 1; i < k; ++i) {
        seq_t s = 0;
        for (size_t j = 0; j < i; ++j) {
            if (dv[i] % dv[j] != 0) continue;
            uint64_t q = dv[i] / dv[j];
            uint64_t *pos = (uint64_t *)bsearch(&q, dv, k, sizeof(uint64_t), A378214_cmp);
            size_t qi = (size_t)(pos - dv);
            if (fv[qi]) s += av[j];
        }
        av[i] = -s;
    }
    seq_t res = av[k - 1];
    mem_free(av);
    free(dv);
    free(fv);
    return res;
}
