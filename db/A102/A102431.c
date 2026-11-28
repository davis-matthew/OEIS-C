/*
 * A102431  Row sums of A102430.
 * https://oeis.org/A102431
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=2..n} T(n,k), T(n,k) = number of partitions of n
 *            into powers of k; T(1,k) = 1, T(m,k) = T(m-1,k) + (k divides m ?
 *            T(m/k,k) : 0)
 * Range:     u8 n <= 29, u16 n <= 155, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    size_t N = (size_t)n;
    seq_t *dp = mem_new(seq_t, N + 1);
    seq_t total = 0;
    for (size_t k = 2; k <= N; k++) {
        dp[1] = 1;
        for (size_t m = 2; m <= N; m++) {
            seq_t v = dp[m - 1];
            if (m % k == 0) v += dp[m / k];
            dp[m] = v;
        }
        total += dp[N];
    }
    mem_free(dp);
    return total;
}
