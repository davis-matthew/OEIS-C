/*
 * A147871  Expansion of Product_{k > 0} (1 + A147665(k)*x^k).
 * https://oeis.org/A147871
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Product_{k>0} (1 + f(k)*x^k), f = A147665; f(0)=0,
 *            f(1)=f(2)=1, f(n)=f(f(n-1))+r(n), computed by 0/1-knapsack DP
 *            over parts k
 * Range:     u8 n <= 14, u16 n <= 34, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 43 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A147665_cache = NULL;
static idx_t  A147665_cache_len = 0;
static idx_t  A147665_computed_upto = 2;

static seq_t A147665_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1 || n == 2) return (seq_t)1;

    if (A147665_cache == NULL) {
        A147665_cache_len = 3;
        A147665_cache = mem_new(seq_t, (size_t)A147665_cache_len);
        if (A147665_cache == NULL) return (seq_t)0;
        A147665_cache[0] = (seq_t)0;
        A147665_cache[1] = (seq_t)1;
        A147665_cache[2] = (seq_t)1;
        A147665_computed_upto = 2;
    }

    if (n + 1 > A147665_cache_len) {
        size_t new_len = (size_t)(n + 1);
        seq_t *tmp = mem_resize(seq_t, A147665_cache, new_len);
        if (tmp == NULL) return (seq_t)0;
        A147665_cache = tmp;
        A147665_cache_len = (idx_t)new_len;
    }

    for (idx_t i = A147665_computed_upto + 1; i <= n; ++i)
    {
        seq_t a_prev   = A147665_cache[i - 1];
        seq_t a_a_prev = A147665_cache[(idx_t)a_prev];

        idx_t k  = i / 3;
        seq_t ak = A147665_cache[k];

        seq_t r;
        if (i % 3 == 0 || i % 3 == 1) {
            r = A147665_cache[(idx_t)ak];
        } else {
            idx_t idx = i - (idx_t)ak;
            r = A147665_cache[idx];
        }

        A147665_cache[i] = a_a_prev + r;
    }

    if (n > A147665_computed_upto) A147665_computed_upto = n;
    return A147665_cache[n];
}

seq_t a(idx_t n)
{
    seq_t *dp = mem_new(seq_t, (size_t)(n + 1));
    seq_t result;
    idx_t k, j;
    if (dp == NULL) return (seq_t)0;
    dp[0] = (seq_t)1;
    for (k = 1; k <= n; k++) {
        seq_t fk = A147665_a(k);
        for (j = n; j >= k; j--) {
            dp[j] += fk * dp[j - k];
        }
    }
    result = dp[n];
    mem_free(dp);
    return result;
}
