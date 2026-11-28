/*
 * A033859  Numbers k such that A033831(k) = A034444(k) where A034444(k) =
 *          number of unitary divisors of k.
 * https://oeis.org/A033859
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k such that A033831(k) = 2^omega(k) = A034444(k);
 *            computed by a sieve-free search with a cache of found terms
 * Range:     u8 n <= 24, u16 n <= 4925, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A033859_terms = NULL;
static size_t A033859_cnt = 0, A033859_cap = 0;
static uint64_t A033859_next = 1;

static bool A033859_test(uint64_t k)
{
    uint64_t count = 0, i;
    for (i = 1; i <= k / i; ++i)
    {
        if (k % i == 0)
        {
            uint64_t d1 = i, d2 = k / i;
            if (d1 >= 3 && d2 + 2 <= d1) ++count;
            if (d2 != d1 && d2 >= 3 && d1 + 2 <= d2) ++count;
        }
    }
    uint64_t m = k, w = 0, p;
    for (p = 2; p * p <= m; ++p)
    {
        if (m % p == 0)
        {
            ++w;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) ++w;
    return count == ((uint64_t)1 << w);
}

seq_t a(idx_t n)
{
    while (A033859_cnt < (size_t)n)
    {
        uint64_t k = A033859_next++;
        if (A033859_test(k))
        {
            if (A033859_cnt == A033859_cap)
            {
                A033859_cap = A033859_cap ? A033859_cap * 2 : 1024;
                A033859_terms = (uint64_t *)realloc(A033859_terms, A033859_cap * sizeof(uint64_t));
            }
            A033859_terms[A033859_cnt++] = k;
        }
    }
    return (seq_t)A033859_terms[n - 1];
}
