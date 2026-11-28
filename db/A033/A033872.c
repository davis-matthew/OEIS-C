/*
 * A033872  Numbers k such that A033831(k) is prime.
 * https://oeis.org/A033872
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k such that A033831(k) is prime; computed by a
 *            search over k, caching the terms found
 * Range:     u8 n <= 133, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static idx_t A033831_count(idx_t n)
{
    idx_t count = 0;
    idx_t i;
    for (i = 1; i <= n / i; ++i)
    {
        if (n % i == 0)
        {
            idx_t d1 = i;
            idx_t d2 = n / i;
            if (d1 >= 3 && d2 <= d1 - 2)
                ++count;
            if (d2 != d1 && d2 >= 3 && d1 <= d2 - 2)
                ++count;
        }
    }
    return count;
}

static bool A033872_small_prime(idx_t c)
{
    idx_t i;
    if (c < 2) return false;
    for (i = 2; i * i <= c; ++i)
        if (c % i == 0) return false;
    return true;
}

static idx_t *A033872_terms = NULL;
static size_t A033872_cnt = 0;
static size_t A033872_cap = 0;
static idx_t A033872_last = 0;

seq_t a(idx_t n)
{
    while (A033872_cnt < (size_t)n)
    {
        idx_t k = ++A033872_last;
        if (A033872_small_prime(A033831_count(k)))
        {
            if (A033872_cnt == A033872_cap)
            {
                A033872_cap = A033872_cap ? A033872_cap * 2 : 1024;
                A033872_terms = (idx_t *)realloc(A033872_terms, A033872_cap * sizeof(idx_t));
            }
            A033872_terms[A033872_cnt++] = k;
        }
    }
    return (seq_t)A033872_terms[n - 1];
}
