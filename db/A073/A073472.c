/*
 * A073472  Trisection of A007294.
 * https://oeis.org/A073472
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007294(3*n+2), where A007294(m) is the number of
 *            partitions of m into nonzero triangular numbers (computed by
 *            coin-change DP)
 * Range:     u8 n <= 13, u16 n <= 47, u32 n <= 197, u64 n <= 972,
 *            u128 n <= 5564, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t A007294_a(idx_t n) {
    seq_t *dp = mem_new(seq_t, (n + 1));
    mem_set(dp, 0, (n + 1) * sizeof(seq_t));
    dp[0] = 1;
    for (idx_t k = 1; ; k++) {
        idx_t tri = k * (k + 1) / 2;
        if (tri > n) break;
        for (idx_t i = tri; i <= n; i++) {
            dp[i] += dp[i - tri];
        }
    }
    seq_t result = dp[n];
    mem_free(dp);
    return result;
}

seq_t a(idx_t n) {
    return A007294_a(3 * n + 2);
}
