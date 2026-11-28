/*
 * A348936  Numbers k congruent to 1 or 5 mod 6, for which
 *          A064989(A064989(sigma(k^2))) > A064989(A064989(k^2)), where
 *          A064989 shifts the prime factorization one step towards lower
 *          primes, and sigma is the sum of divisors function.
 * https://oeis.org/A348936
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with k mod 6 in {1,5} and
 *            A064989(A064989(sigma(k^2))) > A064989(A064989(k^2)); found by a
 *            sequential search with caching
 * Range:     u8 n <= 44, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A064989_pp(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p)
        if (is_prime((idx_t)p)) return p;
}

static uint64_t A064989_ap(uint64_t m)
{
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    uint64_t res = 1;
    factor_u64(m, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i)
    {
        if (pr[i] == 2) continue;
        uint64_t b = A064989_pp(pr[i]);
        for (uint64_t j = 0; j < ex[i]; ++j) res *= b;
    }
    return res;
}

static uint64_t A348936_sigma_sq(uint64_t k)
{
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    uint64_t res = 1;
    factor_u64(k, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i)
    {
        uint64_t s = 1, t = 1;
        for (uint64_t j = 0; j < 2 * ex[i]; ++j)
        {
            t *= pr[i];
            s += t;
        }
        res *= s;
    }
    return res;
}

static bool A348936_test(uint64_t k)
{
    uint64_t s = A348936_sigma_sq(k);
    uint64_t lhs = A064989_ap(A064989_ap(s));
    uint64_t ak = A064989_ap(k);
    uint64_t rhs = A064989_ap(ak * ak);
    return lhs > rhs;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t count = 0, cap = 0;
    static uint64_t next_k = 1;

    if (n < 1) return 0;
    while (count < (size_t)n)
    {
        uint64_t k = next_k;
        /* advance to next candidate */
        next_k += (k % 6 == 1) ? 4 : 2;
        if (A348936_test(k))
        {
            if (count == cap)
            {
                cap = cap ? cap * 2 : 64;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            }
            terms[count++] = k;
        }
    }
    return (seq_t)terms[n - 1];
}
