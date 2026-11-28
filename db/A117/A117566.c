/*
 * A117566  Strip A117488 of r-1 row values 1,2,5,10,20,36,65 ... A000712.
 * https://oeis.org/A117566
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [x^(n+k-2)] Product_{i=1..n-1} 1/(1-x^i)^2, 1<=k<=n,
 *            read by rows (A117488(n,n+k-1)); partitions into 2 kinds with
 *            parts <= n-1
 * Range:     u8 n <= 19, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t m) {
  idx_t n = 1;
  while (n * (n + 1) / 2 < m) n++;
  idx_t k = m - n * (n - 1) / 2;
  idx_t j = n + k - 2;
  seq_t *c = mem_new(seq_t, (size_t)(j + 1));
  c[0] = 1;
  for (idx_t i = 1; i + 1 <= n; i++) {
    for (int rep = 0; rep < 2; rep++) {
      for (idx_t t = i; t <= j; t++) c[t] += c[t - i];
    }
  }
  seq_t r = c[j];
  mem_free(c);
  return r;
}
