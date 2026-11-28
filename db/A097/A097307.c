/*
 * A097307  Row sums of array A097306.
 * https://oeis.org/A097307
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=1..ceiling(n/2)} A097306(n,k), where A097306(n,k)
 *            = number of partitions of n into odd parts each <= 2k-1
 *            (coin-change DP, summing dp[n] after each odd coin added)
 * Range:     u8 n <= 17, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = (idx_t)((n + 1) / 2);
    seq_t *dp = mem_new(seq_t, (size_t)(n + 1));
    for (idx_t i = 0; i <= n; ++i) dp[i] = 0;
    dp[0] = 1;
    seq_t total = 0;
    for (idx_t t = 1; t <= m; ++t) {
        idx_t coin = 2 * t - 1;
        for (idx_t s = coin; s <= n; ++s) {
            dp[s] = dp[s] + dp[s - coin];
        }
        total = total + dp[n];
    }
    mem_free(dp);
    return total;
}
