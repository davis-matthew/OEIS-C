/*
 * A135687  a(n) = a(n-1) - A004001(n)*a(n-2), a(1) = 1, a(2) = 1.
 * https://oeis.org/A135687
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, less
 * Formula:   a(n) = a(n-1) - A004001(n)*a(n-2), a(1) = 1, a(2) = 1, where
 *            A004001(n) = A004001(A004001(n-1)) + A004001(n-A004001(n-1)),
 *            A004001(1) = A004001(2) = 1
 * Range:     i8 n <= 10, i16 n <= 14, i32 n <= 23, i64 n <= 39, i128 n <= 66,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
  if (n < 1) return 0;
  if (n <= 2) return 1;

  idx_t *h = (idx_t *)calloc((size_t)n + 1, sizeof(idx_t));
  if (!h) return 0;
  h[1] = 1;
  h[2] = 1;
  for (idx_t i = 3; i <= n; i++) {
    idx_t p = h[i - 1];
    h[i] = h[p] + h[i - p];
  }

  seq_t x = 1; /* a(i-2) */
  seq_t y = 1; /* a(i-1) */
  for (idx_t i = 3; i <= n; i++) {
    seq_t z = y - (seq_t)h[i] * x;
    x = y;
    y = z;
  }
  free(h);
  return y;
}
