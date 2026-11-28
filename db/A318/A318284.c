/*
 * A318284  Number of multiset partitions of a multiset whose multiplicities
 *          are the prime indices of n.
 * https://oeis.org/A318284
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001055(A181821(n)); computed as the number of multiset
 *            partitions of a multiset with multiplicity vector = prime
 *            indices of n, via knapsack DP over sub-multisets (mixed-radix
 *            coded)
 * Range:     u8 n <= 58, u16 n <= 192, u32 n <= 700, u64 n <= 700,
 *            u128 n <= 700, big any n
 * Validated: full, pass, 700 terms through n = 700 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint64_t A318284_pi(uint64_t p) {
  uint64_t cnt = 0;
  for (uint64_t q = 2; q <= p; q++) {
    bool pr = true;
    for (uint64_t d = 2; d * d <= q; d++) {
      if (q % d == 0) { pr = false; break; }
    }
    if (pr) cnt++;
  }
  return cnt;
}

seq_t a(idx_t n) {
  int e[80];
  int k = 0;
  uint64_t m = (uint64_t)n;
  for (uint64_t p = 2; p * p <= m || m > 1; p++) {
    if (p * p > m) {
      /* m is prime */
      int ix = (int)A318284_pi(m);
      e[k++] = ix;
      m = 1;
      break;
    }
    if (m % p == 0) {
      int ix = (int)A318284_pi(p);
      while (m % p == 0) {
        m /= p;
        e[k++] = ix;
      }
    }
  }
  size_t P = 1;
  for (int i = 0; i < k; i++) P *= (size_t)(e[i] + 1);
  int *dig = (int *)malloc(sizeof(int) * (P * (size_t)(k > 0 ? k : 1)));
  for (size_t r = 0; r < P; r++) {
    size_t t = r;
    for (int i = 0; i < k; i++) {
      dig[r * (size_t)k + i] = (int)(t % (size_t)(e[i] + 1));
      t /= (size_t)(e[i] + 1);
    }
  }
  seq_t *g = mem_new(seq_t, P);
  g[0] = 1;
  for (size_t c = 1; c < P; c++) {
    for (size_t r = c; r < P; r++) {
      bool ok = true;
      for (int i = 0; i < k; i++) {
        if (dig[r * (size_t)k + i] < dig[c * (size_t)k + i]) { ok = false; break; }
      }
      if (ok) g[r] += g[r - c];
    }
  }
  seq_t res = g[P - 1];
  mem_free(g);
  free(dig);
  return res;
}
