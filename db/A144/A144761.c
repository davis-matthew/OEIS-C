/*
 * A144761  Integers n such that Phi(2, a(n)) = A144741(a(n)) > Phi(2, k) for
 *          0 < k < a(n).
 * https://oeis.org/A144761
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th strict record of A144741(k) = sum_{p|k} pi(k/p) -
 *            C(omega(k),2); computed by sieve with doubling limit
 * Range:     u8 n <= 20, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A144761_rec = 0;
static size_t A144761_cnt = 0;
static uint64_t A144761_lim = 0;

static void A144761_build(uint64_t L)
{
    uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *pi = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    if (!spf || !pi) { free(spf); free(pi); return; }
    for (uint64_t i = 2; i <= L; ++i) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (uint64_t i = 1; i <= L; ++i)
        pi[i] = pi[i - 1] + ((i >= 2 && spf[i] == i) ? 1 : 0);

    free(A144761_rec);
    size_t cap = 64;
    A144761_rec = (uint64_t *)malloc(cap * sizeof(uint64_t));
    A144761_cnt = 0;
    long long best = 0;
    for (uint64_t k = 2; k <= L; ++k) {
        uint64_t t = k;
        long long sum = 0;
        long long w = 0;
        while (t > 1) {
            uint32_t p = spf[t];
            while (t % p == 0) t /= p;
            sum += pi[k / p];
            ++w;
        }
        long long f = sum - w * (w - 1) / 2;
        if (f > best) {
            best = f;
            if (A144761_cnt == cap) {
                cap *= 2;
                A144761_rec = (uint64_t *)realloc(A144761_rec, cap * sizeof(uint64_t));
            }
            A144761_rec[A144761_cnt++] = k;
        }
    }
    A144761_lim = L;
    free(spf);
    free(pi);
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A144761_lim == 0) A144761_build(1024);
    while ((uint64_t)n > A144761_cnt) {
        uint64_t old = A144761_lim;
        A144761_build(old * 2);
        if (A144761_lim == old) return (seq_t)0;
    }
    return (seq_t)A144761_rec[n - 1];
}
