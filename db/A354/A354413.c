/*
 * A354413  Expansion of e.g.f. 1/(2 - exp(x))^x.
 * https://oeis.org/A354413
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} A052862(k) * binomial(n-1,k-1) *
 *            a(n-k), with A052862(k) = 2*k*A000670(k-2) for k >= 3,
 *            A052862(2) = 2, A052862(0) = A052862(1) = 0
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 18, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A354413_fub = NULL;
static idx_t  A354413_fubN = 0;
static size_t A354413_fubCap = 0;

static void A354413_ensure_fub(idx_t target)
{
    if (target < A354413_fubN)
        return;
    if ((size_t)target + 1 > A354413_fubCap)
    {
        size_t nc = (size_t)target + 1;
        seq_t *p = mem_resize(seq_t, A354413_fub, nc);
        if (!p) return;
        A354413_fub = p;
        A354413_fubCap = nc;
    }
    for (idx_t i = A354413_fubN; i <= target; ++i)
    {
        if (i == 0) { A354413_fub[0] = (seq_t)1; continue; }
        seq_t sum = (seq_t)0;
        seq_t binom = (seq_t)1;
        for (idx_t k = 0; k < i; ++k)
        {
            sum = sum + binom * A354413_fub[k];
            if (k + 1 < i)
            {
                seq_t prod = binom * (seq_t)(i - k);
                binom = prod / (seq_t)(k + 1);
            }
        }
        A354413_fub[i] = sum;
    }
    A354413_fubN = target + 1;
}

static seq_t A052862_a(idx_t n)
{
    if (n == 0 || n == 1) return (seq_t)0;
    if (n == 2) return (seq_t)2;
    idx_t k = n - 2;
    A354413_ensure_fub(k);
    return (seq_t)2 * (seq_t)n * A354413_fub[k];
}

static seq_t *A354413_memo = NULL;
static idx_t  A354413_cnt = 0;
static size_t A354413_cap = 0;

seq_t a(idx_t n)
{
    if (n < A354413_cnt)
        return A354413_memo[n];

    if ((size_t)n + 1 > A354413_cap)
    {
        size_t nc = (size_t)n + 1;
        seq_t *p = mem_resize(seq_t, A354413_memo, nc);
        if (!p) return (seq_t)0;
        A354413_memo = p;
        A354413_cap = nc;
    }

    for (idx_t m = A354413_cnt; m <= n; ++m)
    {
        if (m == 0) { A354413_memo[0] = (seq_t)1; continue; }
        seq_t sum = (seq_t)0;
        seq_t binom = (seq_t)1; /* C(m-1, k-1) */
        for (idx_t k = 1; k <= m; ++k)
        {
            sum = sum + A052862_a(k) * binom * A354413_memo[m - k];
            if (k < m)
            {
                seq_t prod = binom * (seq_t)(m - k);
                binom = prod / (seq_t)k;
            }
        }
        A354413_memo[m] = sum;
    }
    A354413_cnt = n + 1;
    return A354413_memo[n];
}
