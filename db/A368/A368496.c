/*
 * A368496  Squarefree numbers k such that A368207(k^2) <> k+(sigma(k^2)-1)/2.
 * https://oeis.org/A368496
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th squarefree k for which k^2 has a divisor d
 *            with k/sqrt(2) < d < k, i.e. a factorization k^2 = d*e with d <
 *            e < 2d. (This divisor-window test stands in for the Bacher count
 *            A368207(k^2) <> k + (sigma(k^2)-1)/2; it was inferred, not
 *            proven. It matches all 24 listed terms, and ha...
 * Range:     u8 n <= 16, u16 n <= 1071, u32 n <= 1071, u64 n <= 1071,
 *            u128 n <= 1071, big any n
 * Validated: full, pass, 1071 terms through n = 1071 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

/* Returns true if k is squarefree and k^2 has a divisor d, k/sqrt2 < d < k. */
static bool A368496_test(uint64_t k)
{
    uint64_t pr[20];
    int np = 0;
    uint64_t m = k;
    for (uint64_t p = 2; p * p <= m; ++p)
    {
        if (m % p == 0)
        {
            m /= p;
            if (m % p == 0) return false;   /* not squarefree */
            pr[np++] = p;
        }
    }
    if (m > 1) pr[np++] = m;
    if (np < 2) return false;               /* 1 or prime: divisors 1,p,p^2 only */

    /* enumerate divisors of k^2 = prod p^2 */
    size_t total = 1;
    for (int i = 0; i < np; ++i) total *= 3;
    uint64_t *divs = (uint64_t *)malloc(total * sizeof(uint64_t));
    if (!divs) return false;
    size_t cnt = 1;
    divs[0] = 1;
    for (int i = 0; i < np; ++i)
    {
        size_t cur = cnt;
        uint64_t p = pr[i];
        for (size_t j = 0; j < cur; ++j)
        {
            uint64_t d1 = divs[j] * p;
            divs[cnt++] = d1;
            divs[cnt++] = d1 * p;
        }
    }
    bool found = false;
    uint64_t kk = k * k;
    for (size_t j = 0; j < cnt; ++j)
    {
        uint64_t d = divs[j];
        if (d < k && 2 * d * d > kk) { found = true; break; }
    }
    free(divs);
    return found;
}

static uint64_t *A368496_terms = NULL;
static size_t A368496_cnt = 0, A368496_cap = 0;
static uint64_t A368496_next_k = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A368496_cnt < (size_t)n)
    {
        uint64_t k = A368496_next_k++;
        if (A368496_test(k))
        {
            if (A368496_cnt == A368496_cap)
            {
                size_t nc = A368496_cap ? A368496_cap * 2 : 256;
                uint64_t *t = (uint64_t *)realloc(A368496_terms, nc * sizeof(uint64_t));
                if (!t) return 0;
                A368496_terms = t;
                A368496_cap = nc;
            }
            A368496_terms[A368496_cnt++] = k;
        }
    }
    return (seq_t)A368496_terms[n - 1];
}
