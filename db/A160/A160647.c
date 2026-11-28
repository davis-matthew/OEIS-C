/*
 * A160647  Self-convolution of sequence A001402.
 * https://oeis.org/A160647
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=0..n-1} A001402(k)*A001402(n-1-k), where
 *            A001402(n) = number of partitions of n into at most 6 parts
 * Range:     u8 n <= 9, u16 n <= 26, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
  if (n < 1) return 0;
  idx_t m = n - 1;
  seq_t *dp = mem_new(seq_t, (size_t)m + 1);
  if (!dp) return 0;
  dp[0] = 1;
  for (idx_t part = 1; part <= 6; part++) {
    for (idx_t i = part; i <= m; i++) {
      dp[i] += dp[i - part];
    }
  }
  seq_t s = 0;
  for (idx_t k = 0; k <= m; k++) {
    s += dp[k] * dp[m - k];
  }
  mem_free(dp);
  return s;
}
