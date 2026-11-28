/*
 * A147869  Expansion of Product_{k>0} (1 + A004001(k)*x^k).
 * https://oeis.org/A147869
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Product_{k>0} (1 + f(k)*x^k), f(k) = A004001(k),
 *            computed by 0/1 knapsack DP; f(k) = f(f(k-1)) + f(k-f(k-1)),
 *            f(1)=f(2)=1
 * Range:     u8 n <= 13, u16 n <= 31, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 42 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t sz = n + 3;
    idx_t *h = (idx_t *)malloc((size_t)sz * sizeof(idx_t));
    seq_t *dp = mem_new(seq_t, (size_t)n + 1);
    idx_t i, j, k;
    seq_t res;

    h[0] = 0;
    h[1] = 1;
    h[2] = 1;
    for (i = 3; i <= n; i++) {
        idx_t p = h[i - 1];
        h[i] = h[p] + h[i - p];
    }

    dp[0] = 1;
    for (k = 1; k <= n; k++) {
        seq_t fk = (seq_t)h[k];
        for (j = n; j >= k; j--) {
            dp[j] += fk * dp[j - k];
        }
    }
    res = dp[n];
    mem_free(dp);
    free(h);
    return res;
}
