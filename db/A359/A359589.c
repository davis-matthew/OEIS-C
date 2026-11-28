/*
 * A359589  Dirichlet inverse of function f(n) = (-1 + gcd(A003415(n),
 *          A276086(n))), where A003415 is the arithmetic derivative and
 *          A276086 is the primorial base exp-function.
 * https://oeis.org/A359589
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1, a(n) = -Sum_{d|n, d<n} (A327858(n/d)-1) * a(d), where
 *            A327858(m) = gcd(m', A276086(m)) = gcd(m', A276086(m) mod m') (exact; m' =
 *            A003415(m) > 0 for m > 1, and A327858(1) = A276086(1) = 2); the table is
 *            extended geometrically, sums and products only (exact mod 2^w)
 * Range:     i8 n <= 206, i16 n <= 20249, i32 n <= 30030, i64 n <= 30030,
 *            i128 n <= 30030, big any n
 * Validated: full, pass, 30030 terms through n = 30030 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A359589_tab = NULL;
static idx_t A359589_len = 0;

static bool A359589_isp(uint64_t c)
{
    if (c < 2) return false;
    for (uint64_t d = 2; d * d <= c; ++d) if (c % d == 0) return false;
    return true;
}

/* A327858(n) - 1 */
static uint64_t A359589_f(idx_t n)
{
    if (n == 1) return 1;
    uint64_t der = 0;
    {
        idx_t rem = n;
        for (idx_t p = 2; p * p <= rem; ++p) {
            int e = 0;
            while (rem % p == 0) { rem /= p; ++e; }
            if (e > 0) der += (uint64_t)(n / p) * (uint64_t)e;
        }
        if (rem > 1) der += (uint64_t)(n / rem);
    }
    unsigned __int128 ex = 1 % der;                  /* A276086(n) mod der */
    {
        idx_t rem = n;
        uint64_t p = 2;
        while (rem > 0) {
            idx_t d = rem % p;
            rem /= p;
            for (idx_t i = 0; i < d; ++i) ex = ex * p % der;
            do ++p; while (!A359589_isp(p));
        }
    }
    uint64_t x = der, y = (uint64_t)ex;
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x - 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n <= A359589_len) return A359589_tab[n];

    idx_t N = 2 * A359589_len > n ? 2 * A359589_len : n;
    if (N < 1024) N = 1024;
    seq_t *f = mem_new(seq_t, (size_t)N + 1);
    seq_t *acc = mem_new(seq_t, (size_t)N + 1);
    for (idx_t k = 1; k <= N; ++k) f[k] = (seq_t)A359589_f(k);

    for (idx_t d = 1; d <= N; ++d) {
        seq_t ad;
        if (d == 1) ad = 1;
        else ad = -acc[d];
        acc[d] = ad;                                 /* now holds a(d) */
        for (idx_t k = 2; k <= N / d; ++k)
            if (f[k] != 0) acc[k * d] += f[k] * ad;
    }

    mem_free(f);
    if (A359589_tab) mem_free(A359589_tab);
    A359589_tab = acc;
    A359589_len = N;
    return A359589_tab[n];
}
