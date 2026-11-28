/*
 * A167701  Records for partitions into distinct odd squares, cf. A167700.
 * https://oeis.org/A167701
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record value of A167700(m), m >= 0, where A167700(m)
 *            is the number of partitions of m into distinct odd squares;
 *            computed by a 0/1-knapsack DP over odd squares up to a doubling
 *            limit L, then a scan for records
 * Range:     u8 n <= 45, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t L = 1024;
    for (;;) {
        seq_t *dp = mem_new(seq_t, (size_t)(L + 1));
        dp[0] = 1;
        for (idx_t k = 0; ; ++k) {
            idx_t w = (2 * k + 1) * (2 * k + 1);
            if (w > L) break;
            for (idx_t s = L; s >= w; --s) dp[s] = dp[s] + dp[s - w];
        }
        seq_t best = 0;
        idx_t cnt = 0;
        seq_t result = 0;
        bool found = false;
        for (idx_t m = 0; m <= L; ++m) {
            if (dp[m] > best) {
                best = dp[m];
                ++cnt;
                if (cnt == n) {
                    result = best;
                    found = true;
                    break;
                }
            }
        }
        mem_free(dp);
        if (found) return result;
        if (L > ((idx_t)1 << 22)) return result;
        L *= 2;
    }
}
