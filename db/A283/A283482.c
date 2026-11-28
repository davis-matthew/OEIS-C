/*
 * A283482  Positions of even terms in A004001.
 * https://oeis.org/A283482
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th even term of A004001, where
 *            A004001(k) = A004001(A004001(k-1)) + A004001(k-A004001(k-1)),
 *            A004001(1)=A004001(2)=1 (computed by sieve-like scan)
 * Range:     u8 n <= 140, u16 n <= 8264, u32 n <= 8264, u64 n <= 8264,
 *            u128 n <= 8264, big any n
 * Validated: full, pass, 8264 terms through n = 8264 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *pos_cache = NULL;
static uint64_t pos_count = 0;

static void A283482_build(uint64_t limit) {
  uint64_t *h = (uint64_t *)malloc((limit + 2) * sizeof(uint64_t));
  uint64_t *p = (uint64_t *)malloc((limit + 2) * sizeof(uint64_t));
  uint64_t cnt = 0, i;
  h[0] = 0;
  h[1] = 1;
  h[2] = 1;
  for (i = 3; i <= limit; i++) {
    uint64_t prev = h[i - 1];
    h[i] = h[prev] + h[i - prev];
  }
  for (i = 1; i <= limit; i++) {
    if ((h[i] & 1) == 0) p[cnt++] = i;
  }
  free(h);
  if (pos_cache) free(pos_cache);
  pos_cache = p;
  pos_count = cnt;
}

seq_t a(idx_t n) {
  if (n < 1) return 0;
  uint64_t limit = 64;
  if (pos_count < n) {
    limit = 64;
    while (1) {
      A283482_build(limit);
      if (pos_count >= n) break;
      limit *= 2;
    }
  }
  return (seq_t)pos_cache[n - 1];
}
