/*
 * A147955  Expansion of Product_{k >= 0} (1 + A147954(k)*x^k).
 * https://oeis.org/A147955
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Product_{k>=1} (1 + f(k)*x^k), f = A147954, a(0)=1;
 *            computed by a 0/1 knapsack DP
 * Range:     u8 n <= 15, u16 n <= 37, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static void A147955_fill(seq_t *f, idx_t n)
{
    idx_t i;
    f[0] = 0;
    if (n >= 1) f[1] = 1;
    if (n >= 2) f[2] = 1;
    for (i = 3; i <= n; i++) {
        idx_t j = (idx_t)f[i - 1];
        if (i <= 5) {
            f[i] = f[j] + f[i - j];
        } else {
            idx_t q = i / 6;
            idx_t jj = (idx_t)f[q];
            seq_t r;
            if (i % 6 < 5) r = f[jj];
            else r = f[i - jj];
            f[i] = f[j] + r;
        }
    }
}

seq_t a(idx_t n)
{
    seq_t *f = mem_new(seq_t, (size_t)n + 1);
    seq_t *dp = mem_new(seq_t, (size_t)n + 1);
    seq_t res;
    idx_t k, j;
    A147955_fill(f, n);
    dp[0] = 1;
    for (k = 1; k <= n; k++) {
        for (j = n; j >= k; j--) {
            dp[j] += f[k] * dp[j - k];
        }
    }
    res = dp[n];
    mem_free(f);
    mem_free(dp);
    return res;
}
