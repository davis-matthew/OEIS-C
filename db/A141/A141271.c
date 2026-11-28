/*
 * A141271  Number of partitions of n into nonzero Mancala numbers (A007952).
 * https://oeis.org/A141271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of partitions of n into parts from {A007952(k),
 *            k>=1} = {1,3,5,9,11,...}; computed by coin-change DP
 * Range:     u8 n <= 37, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static uint64_t A007952_a(uint64_t n) {
    uint64_t i = 0;
    for (uint64_t j = n; j > 0; j--) {
        i = 1 + i + i / j;
    }
    return i;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *dp = mem_new(seq_t, N + 1);
    dp[0] = 1;
    for (uint64_t k = 1;; k++) {
        uint64_t m = A007952_a(k);
        if (m > (uint64_t)n) break;
        size_t c = (size_t)m;
        for (size_t s = c; s <= N; s++) {
            dp[s] += dp[s - c];
        }
    }
    seq_t r = dp[N];
    mem_free(dp);
    return r;
}
