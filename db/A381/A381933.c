/*
 * A381933  a(n) is the number of occurrences of n in A350311.
 * https://oeis.org/A381933
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of subsets of {w(k)} summing to n, where w(k) =
 *            A000930(k+4): w(0)=1, w(1)=2, w(2)=3, w(k)=w(k-1)+w(k-3);
 *            computed by 0/1 subset-sum counting DP
 * Range:     u8 n <= 1573, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *dp = mem_new(seq_t, (size_t)n + 1);
    dp[0] = 1;
    idx_t w[3];
    w[0] = 1; w[1] = 2; w[2] = 3;
    idx_t k = 0;
    while (1) {
        idx_t cur;
        if (k < 3) {
            cur = w[k];
        } else {
            cur = w[(k - 1) % 3] + w[(k - 3) % 3];
            w[k % 3] = cur;
        }
        if (cur > n) break;
        for (idx_t s = n; s >= cur; --s)
            dp[s] += dp[s - cur];
        ++k;
    }
    seq_t r = dp[n];
    mem_free(dp);
    return r;
}
