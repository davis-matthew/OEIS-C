/*
 * A174872  Erroneous version of A088708.
 * https://oeis.org/A174872
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   search, under the hypothesis that this entry is A088708
 *            restricted to factor primes among the first 130 primes (j, k <=
 *            733). List every m = j*k with j < k among those primes such that
 *            m+j-k and m-j+k are both prime, sort ascending, and a(n) is the
 *            n-th one
 * Range:     i8 n <= 7, i16 n <= 49, i32 n <= 49, i64 n <= 49, i128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static bool A174872_isprime(uint64_t n)
{
    if (n < 2) return false;
    if (n < 4) return true;
    if ((n & 1) == 0) return false;
    for (uint64_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return false;
    return true;
}

static int A174872_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static uint64_t *A174872_terms = NULL;
static size_t A174872_len = 0;
static bool A174872_init = false;

static void A174872_build(void)
{
    uint64_t pr[130];
    size_t np = 0;
    for (uint64_t x = 2; np < 130; ++x)
        if (A174872_isprime(x)) pr[np++] = x;
    A174872_terms = (uint64_t *)malloc(np * np * sizeof(uint64_t));
    if (!A174872_terms) abort();
    A174872_len = 0;
    for (size_t i = 0; i < np; ++i)
        for (size_t j = i + 1; j < np; ++j) {
            uint64_t p = pr[i], q = pr[j];
            uint64_t m = p * q;
            uint64_t d = q - p;
            if (m <= d) continue;
            if (!A174872_isprime(m - d)) continue;
            if (!A174872_isprime(m + d)) continue;
            A174872_terms[A174872_len++] = m;
        }
    qsort(A174872_terms, A174872_len, sizeof(uint64_t), A174872_cmp);
    A174872_init = true;
}

seq_t a(idx_t n)
{
    if (!A174872_init) A174872_build();
    if (n == 0 || n > (idx_t)A174872_len) return 0;
    return (seq_t)A174872_terms[n - 1];
}
