/*
 * A135688  a(n) = A004001(n)*a(n-1) + a(n-2), for n > 2, with a(1) = a(2) =
 *          1.
 * https://oeis.org/A135688
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A004001(n)*a(n-1) + a(n-2), for n > 2, with a(1) = a(2) =
 *            1. A004001: h(n) = h(h(n-1)) + h(n-h(n-1)), h(1) = h(2) = 1
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 15, u64 n <= 24, u128 n <= 39,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
  if (n < 3) return (seq_t)1;
  idx_t *h = (idx_t *)malloc((size_t)(n + 1) * sizeof(idx_t));
  if (!h) return (seq_t)0;
  h[0] = 0;
  h[1] = 1;
  h[2] = 1;
  for (idx_t i = 3; i <= n; i++) {
    idx_t p = h[i - 1];
    h[i] = h[p] + h[i - p];
  }
  seq_t pp = 1, p = 1;
  for (idx_t i = 3; i <= n; i++) {
    seq_t c = (seq_t)h[i] * p + pp;
    pp = p;
    p = c;
  }
  free(h);
  return p;
}
