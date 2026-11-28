/*
 * A333942  Number of multiset partitions of a multiset whose multiplicities
 *          are the parts of the n-th composition in standard order.
 * https://oeis.org/A333942
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001055(A057335(n)); computed as the number of multiset
 *            partitions of the multiset with multiplicity vector = parts of
 *            the n-th composition in standard order, via unbounded-knapsack
 *            DP over vectors
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
  int c[70];
  int k = 0;
  int last = 0, pos = 0;
  idx_t m = n;
  while (m) {
    pos++;
    if (m & 1) {
      c[k++] = pos - last;
      last = pos;
    }
    m >>= 1;
  }
  if (k == 0) return (seq_t)1;

  size_t S = 1;
  for (int i = 0; i < k; i++) S *= (size_t)(c[i] + 1);

  unsigned char *digs = (unsigned char *)malloc(S * (size_t)k);
  for (size_t s = 0; s < S; s++) {
    size_t r = s;
    for (int i = 0; i < k; i++) {
      digs[s * k + i] = (unsigned char)(r % (size_t)(c[i] + 1));
      r /= (size_t)(c[i] + 1);
    }
  }

  seq_t *dp = mem_new(seq_t, S);
  dp[0] = (seq_t)1;
  for (size_t v = 1; v < S; v++) {
    const unsigned char *dv = digs + v * k;
    for (size_t t = v; t < S; t++) {
      const unsigned char *dt = digs + t * k;
      bool ok = true;
      for (int i = 0; i < k; i++) {
        if (dt[i] < dv[i]) { ok = false; break; }
      }
      if (ok) dp[t] += dp[t - v];
    }
  }
  seq_t res = dp[S - 1];
  mem_free(dp);
  free(digs);
  return res;
}
